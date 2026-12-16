/**
 * @file main.c
 * @brief Entry point of myPreCompiler.
 *
 * myPreCompiler is a simplified C preprocessor: it resolves #include
 * directives, removes comments, checks that declared variables have valid
 * names and can report processing statistics.
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cli/cli.h"
#include "preprocessor/preprocessor.h"
#include "statistics/statistics.h"
#include "utils/utils.h"

/* Collects size and line count of the input file before processing. */
static int read_input_info(const char *path, Statistics *stats) {
    long size = file_size(path);
    int lines = (size >= 0) ? count_lines(path) : -1;

    if (size < 0 || lines < 0) {
        print_error("cannot read input file '%s': %s", path, strerror(errno));
        return -1;
    }
    if (size == 0) {
        print_error("input file '%s' is empty", path);
        return -1;
    }

    stats->input_path = path;
    stats->input_size = size;
    stats->input_lines = lines;
    return 0;
}

/* Flushes and, for a real file, closes the output stream. */
static int close_output(FILE *output, const char *path) {
    if (output == stdout) {
        if (fflush(stdout) != 0) {
            print_error("cannot write to standard output: %s", strerror(errno));
            return -1;
        }
        return 0;
    }
    if (fclose(output) != 0) {
        print_error("cannot close output file '%s': %s", path, strerror(errno));
        return -1;
    }
    return 0;
}

int main(int argc, char *argv[]) {
    ProgramOptions options;
    const char *program_name = program_basename(argc > 0 ? argv[0] : "myPreCompiler");

    if (parse_arguments(argc, argv, &options) != 0) {
        fprintf(stderr, "Try '%s --help' for more information.\n", program_name);
        return EXIT_FAILURE;
    }
    if (options.show_help) {
        print_usage(stdout, program_name);
        return EXIT_SUCCESS;
    }

    Statistics stats;
    statistics_init(&stats);

    if (read_input_info(options.input_file, &stats) != 0) {
        return EXIT_FAILURE;
    }

    FILE *output = stdout;
    if (options.output_file != NULL) {
        output = fopen(options.output_file, "w");
        if (output == NULL) {
            print_error("cannot open output file '%s': %s", options.output_file, strerror(errno));
            return EXIT_FAILURE;
        }
    }

    int status = preprocess(options.input_file, output, &stats);

    if (close_output(output, options.output_file) != 0) {
        status = -1;
    }
    if (status != 0 && options.output_file != NULL) {
        remove(options.output_file); /* do not leave a partial output behind */
    }

    if (status == 0 && options.verbose) {
        statistics_print(&stats, stderr);
    }

    statistics_free(&stats);
    return (status == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
