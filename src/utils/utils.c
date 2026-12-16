#include "utils.h"

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

void *safe_malloc(size_t size, const char *file, int line) {
    void *memory = malloc(size);
    if (memory == NULL) {
        fprintf(stderr, "fatal: out of memory (%zu bytes) at %s:%d\n", size, file, line);
        exit(EXIT_FAILURE);
    }
    return memory;
}

char *safe_strndup(const char *src, size_t length, const char *file, int line) {
    char *copy = safe_malloc(length + 1, file, line);
    memcpy(copy, src, length);
    copy[length] = '\0';
    return copy;
}

const char *color(FILE *stream, const char *ansi_code) {
    static int enabled[2] = {-1, -1}; /* cached decision for stdout, stderr */
    int index = (stream == stderr) ? 1 : 0;

    if (enabled[index] < 0) {
        const char *no_color = getenv("NO_COLOR");
        enabled[index] = isatty(fileno(stream)) && (no_color == NULL || no_color[0] == '\0');
    }
    return enabled[index] ? ansi_code : "";
}

/* Prints "<label>: <message>" to stderr, the label in bold and @p label_color. */
__attribute__((format(printf, 3, 0)))
static void print_diagnostic(const char *label, const char *label_color, const char *format,
                             va_list args) {
    fprintf(stderr, "%s%s%s:%s ", color(stderr, ANSI_BOLD), color(stderr, label_color), label,
            color(stderr, ANSI_RESET));
    vfprintf(stderr, format, args);
    fputc('\n', stderr);
}

void print_error(const char *format, ...) {
    va_list args;
    va_start(args, format);
    print_diagnostic("error", ANSI_RED, format, args);
    va_end(args);
}

void print_warning(const char *format, ...) {
    va_list args;
    va_start(args, format);
    print_diagnostic("warning", ANSI_MAGENTA, format, args);
    va_end(args);
}

int count_lines(const char *path) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return -1;
    }

    int lines = 0;
    int current;
    int previous = '\n';
    while ((current = fgetc(file)) != EOF) {
        if (current == '\n') {
            lines++;
        }
        previous = current;
    }
    if (previous != '\n') {
        lines++; /* last line has no trailing newline */
    }

    bool read_failed = ferror(file);
    fclose(file);
    return read_failed ? -1 : lines;
}

long file_size(const char *path) {
    struct stat info;
    if (stat(path, &info) != 0) {
        return -1;
    }
    return (long)info.st_size;
}

void compile_regex(regex_t *regex, const char *pattern) {
    int status = regcomp(regex, pattern, REG_EXTENDED);
    if (status != 0) {
        char message[256];
        regerror(status, regex, message, sizeof(message));
        fprintf(stderr, "fatal: invalid regular expression \"%s\": %s\n", pattern, message);
        exit(EXIT_FAILURE);
    }
}
