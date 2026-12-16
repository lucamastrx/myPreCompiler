#include "statistics.h"

#include <stdlib.h>
#include <string.h>

#include "utils/utils.h"

void statistics_init(Statistics *stats) {
    memset(stats, 0, sizeof(*stats));
}

void statistics_add_error(Statistics *stats, const char *filename, int line,
                          const char *identifier, const char *reason) {
    IdentifierError *error = SAFE_MALLOC(sizeof(*error));
    error->filename = SAFE_STRDUP(filename);
    error->line = line;
    error->identifier = SAFE_STRDUP(identifier);
    error->reason = reason;
    error->next = NULL;

    if (stats->errors_tail == NULL) {
        stats->errors = error;
    } else {
        stats->errors_tail->next = error;
    }
    stats->errors_tail = error;
}

void statistics_add_included_file(Statistics *stats, const char *path, int lines, long size) {
    IncludedFile *file = SAFE_MALLOC(sizeof(*file));
    file->path = SAFE_STRDUP(path);
    file->lines = lines;
    file->size = size;
    file->next = NULL;

    if (stats->included_tail == NULL) {
        stats->included_files = file;
    } else {
        stats->included_tail->next = file;
    }
    stats->included_tail = file;
}

void statistics_print(const Statistics *stats, FILE *stream) {
    const char *bold = color(stream, ANSI_BOLD);
    const char *red = color(stream, ANSI_RED);
    const char *green = color(stream, ANSI_GREEN);
    const char *reset = color(stream, ANSI_RESET);

    fprintf(stream, "%s=== myPreCompiler statistics ===%s\n", bold, reset);

    fprintf(stream, "Variables checked        : %s%d%s\n", bold, stats->checked_variables, reset);
    fprintf(stream, "Invalid variable names   : %s%d%s\n", bold, stats->invalid_variables, reset);
    for (const IdentifierError *e = stats->errors; e != NULL; e = e->next) {
        fprintf(stream, "    %s%s:%d:%s '%s' (%s)\n", red, e->filename, e->line, reset,
                e->identifier, e->reason);
    }

    fprintf(stream, "Comment lines removed    : %s%d%s\n", bold, stats->removed_comment_lines, reset);

    fprintf(stream, "Included files           : %s%d%s\n", bold, stats->included_file_count, reset);
    for (const IncludedFile *f = stats->included_files; f != NULL; f = f->next) {
        fprintf(stream, "    %s%s%s: %d lines, %ld bytes\n", green, f->path, reset, f->lines, f->size);
    }

    fprintf(stream, "Input  (before)          : %s: %d lines, %ld bytes\n", stats->input_path,
            stats->input_lines, stats->input_size);
    fprintf(stream, "Output (after)           : %d lines, %ld bytes\n", stats->output_lines,
            stats->output_size);
}

void statistics_free(Statistics *stats) {
    IdentifierError *error = stats->errors;
    while (error != NULL) {
        IdentifierError *next = error->next;
        free(error->filename);
        free(error->identifier);
        free(error);
        error = next;
    }

    IncludedFile *file = stats->included_files;
    while (file != NULL) {
        IncludedFile *next = file->next;
        free(file->path);
        free(file);
        file = next;
    }

    statistics_init(stats);
}
