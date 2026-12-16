#include "preprocessor.h"

#include <errno.h>
#include <libgen.h>
#include <regex.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "comments/comment_remover.h"
#include "declarations/declaration_checker.h"
#include "utils/utils.h"

/* #include "file.h" or #include <file.h>  ->  group 1 = opening delimiter, group 2 = file name */
#define INCLUDE_RE "^[[:space:]]*#[[:space:]]*include[[:space:]]*([\"<])([^\">]+)[\">]"

/** State shared by the whole (recursive) processing of one input file. */
typedef struct {
    FILE *output;
    Statistics *stats;
    DeclarationChecker checker;
    regex_t include_re;
    char *open_files[MAX_INCLUDE_DEPTH]; /* canonical paths of the files being processed */
    int depth;
} Preprocessor;

static int process_file(Preprocessor *pp, const char *path, const char *from_file, int from_line);

/* Reads a whole file into a NUL-terminated heap buffer. */
static char *read_file(const char *path, size_t *size) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        print_error("cannot open '%s': %s", path, strerror(errno));
        return NULL;
    }

    struct stat info;
    if (fstat(fileno(file), &info) != 0) {
        print_error("cannot read '%s': %s", path, strerror(errno));
        fclose(file);
        return NULL;
    }
    if (S_ISDIR(info.st_mode)) {
        print_error("cannot read '%s': is a directory", path);
        fclose(file);
        return NULL;
    }

    size_t expected = (size_t)info.st_size;
    char *buffer = SAFE_MALLOC(expected + 1);
    size_t actual = fread(buffer, 1, expected, file);
    if (actual != expected && ferror(file)) {
        print_error("cannot read '%s': %s", path, strerror(errno));
        free(buffer);
        fclose(file);
        return NULL;
    }
    buffer[actual] = '\0';

    if (fclose(file) != 0) {
        print_error("cannot close '%s': %s", path, strerror(errno));
        free(buffer);
        return NULL;
    }

    *size = actual;
    return buffer;
}

/* Path of @p name included by @p including_file (relative to its directory). */
static char *resolve_include_path(const char *including_file, const char *name) {
    char *copy = SAFE_STRDUP(including_file); /* dirname() may modify its argument */
    const char *directory = dirname(copy);
    char *path;

    if (name[0] == '/' || strcmp(directory, ".") == 0) {
        path = SAFE_STRDUP(name);
    } else {
        size_t size = strlen(directory) + 1 + strlen(name) + 1;
        path = SAFE_MALLOC(size);
        snprintf(path, size, "%s/%s", directory, name);
    }

    free(copy);
    return path;
}

static bool local_file_exists(const char *including_file, const char *name) {
    char *path = resolve_include_path(including_file, name);
    bool exists = (access(path, F_OK) == 0);
    free(path);
    return exists;
}

/* Replaces an #include directive with the processed content of the file. */
static int include_file(Preprocessor *pp, const char *from_file, int from_line, const char *name) {
    char *path = resolve_include_path(from_file, name);
    long size = file_size(path);
    int lines = (size >= 0) ? count_lines(path) : -1;
    int status;

    if (size < 0 || lines < 0) {
        print_error("%s:%d: cannot include '%s': %s", from_file, from_line, name, strerror(errno));
        status = -1;
    } else {
        pp->stats->included_file_count++;
        statistics_add_included_file(pp->stats, path, lines, size);
        status = process_file(pp, path, from_file, from_line);
    }

    free(path);
    return status;
}

/*
 * Processes one line of @p path. @p line_start points into the buffer
 * holding the rest of the file; @p length excludes the newline.
 */
static int process_line(Preprocessor *pp, const char *path, int line_number, char *line_start,
                        size_t length, CommentState *comments) {
    Statistics *stats = pp->stats;
    int status = 0;

    if (length > 0 && line_start[length - 1] == '\r') {
        length--; /* tolerate Windows line endings */
    }

    bool was_in_comment = comments->in_block_comment;
    bool had_comment = remove_comments(line_start, length, comments);
    if (!was_in_comment && comments->in_block_comment) {
        comments->opened_at_line = line_number;
    }
    if (had_comment) {
        stats->removed_comment_lines++;
        /* Drop the blanks left where the comment was. */
        while (length > 0 && (line_start[length - 1] == ' ' || line_start[length - 1] == '\t')) {
            length--;
        }
    }

    char *line = SAFE_STRNDUP(line_start, length);
    char *include_name = NULL;
    bool expand_include = false;
    regmatch_t match[3];

    if (regexec(&pp->include_re, line, 3, match, 0) == 0) {
        bool angle_brackets = (line[match[1].rm_so] == '<');
        include_name = SAFE_STRNDUP(line + match[2].rm_so, (size_t)(match[2].rm_eo - match[2].rm_so));
        /* A <header> that does not exist next to the including file is a
         * system header such as <stdio.h>: out of scope, keep the directive. */
        expand_include = !angle_brackets || local_file_exists(path, include_name);
    }

    if (expand_include) {
        status = include_file(pp, path, line_number, include_name);
    } else {
        checker_learn_types(&pp->checker, line, line_start, stats, path, line_number);

        int written = fprintf(pp->output, "%s\n", line);
        if (written < 0) {
            print_error("cannot write output: %s", strerror(errno));
            status = -1;
        } else {
            stats->output_lines++;
            stats->output_size += written;
            checker_check_line(&pp->checker, line, stats, path, line_number);
        }
    }

    free(include_name);
    free(line);
    return status;
}

static int process_file(Preprocessor *pp, const char *path, const char *from_file, int from_line) {
    if (pp->depth >= MAX_INCLUDE_DEPTH) {
        print_error("%s:%d: #include nested too deeply (limit is %d)", from_file, from_line,
                    MAX_INCLUDE_DEPTH);
        return -1;
    }

    char *canonical = realpath(path, NULL);
    if (canonical == NULL) {
        print_error("cannot open '%s': %s", path, strerror(errno));
        return -1;
    }
    for (int i = 0; i < pp->depth; i++) {
        if (strcmp(pp->open_files[i], canonical) == 0) {
            print_error("%s:%d: circular #include of '%s'", from_file, from_line, path);
            free(canonical);
            return -1;
        }
    }

    size_t size;
    char *buffer = read_file(path, &size);
    if (buffer == NULL) {
        free(canonical);
        return -1;
    }
    pp->open_files[pp->depth++] = canonical;

    CommentState comments = {.in_block_comment = false, .opened_at_line = 0};
    int status = 0;
    int line_number = 1;
    size_t offset = 0;

    while (offset < size && status == 0) {
        char *line = buffer + offset;
        char *newline = memchr(line, '\n', size - offset);
        size_t length = (newline != NULL) ? (size_t)(newline - line) : size - offset;

        status = process_line(pp, path, line_number, line, length, &comments);
        offset += length + 1;
        line_number++;
    }

    if (status == 0 && comments.in_block_comment) {
        print_warning("%s:%d: unterminated comment", path, comments.opened_at_line);
    }

    pp->depth--;
    free(canonical);
    free(buffer);
    return status;
}

int preprocess(const char *input_path, FILE *output, Statistics *stats) {
    Preprocessor pp = {.output = output, .stats = stats, .depth = 0};

    checker_init(&pp.checker);
    compile_regex(&pp.include_re, INCLUDE_RE);

    int status = process_file(&pp, input_path, NULL, 0);

    regfree(&pp.include_re);
    checker_free(&pp.checker);
    return status;
}
