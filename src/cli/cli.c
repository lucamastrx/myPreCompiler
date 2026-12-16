#include "cli.h"

#include <string.h>

#include "utils/utils.h"

/*
 * Stores @p value into @p slot, rejecting empty values and duplicates.
 * @p option is the flag as typed by the user, @p what describes the value.
 */
static int set_option(const char **slot, const char *value, const char *option, const char *what) {
    if (value == NULL || value[0] == '\0') {
        print_error("option '%s' requires a file name", option);
        return -1;
    }
    if (*slot != NULL) {
        print_error("more than one %s specified", what);
        return -1;
    }
    *slot = value;
    return 0;
}

int parse_arguments(int argc, char *argv[], ProgramOptions *options) {
    options->input_file = NULL;
    options->output_file = NULL;
    options->verbose = false;
    options->show_help = false;

    for (int i = 1; i < argc; i++) {
        const char *arg = argv[i];
        int status = 0;

        if (strcmp(arg, "-h") == 0 || strcmp(arg, "--help") == 0) {
            options->show_help = true;
            return 0;
        } else if (strcmp(arg, "-v") == 0 || strcmp(arg, "--verbose") == 0) {
            options->verbose = true;
        } else if (strcmp(arg, "-i") == 0 || strcmp(arg, "--in") == 0) {
            const char *value = (i + 1 < argc) ? argv[++i] : NULL;
            status = set_option(&options->input_file, value, arg, "input file");
        } else if (strncmp(arg, "--in=", 5) == 0) {
            status = set_option(&options->input_file, arg + 5, "--in", "input file");
        } else if (strcmp(arg, "-o") == 0 || strcmp(arg, "--out") == 0) {
            const char *value = (i + 1 < argc) ? argv[++i] : NULL;
            status = set_option(&options->output_file, value, arg, "output file");
        } else if (strncmp(arg, "--out=", 6) == 0) {
            status = set_option(&options->output_file, arg + 6, "--out", "output file");
        } else if (arg[0] == '-' && arg[1] != '\0') {
            print_error("unknown option '%s'", arg);
            status = -1;
        } else {
            /* Positional argument: the input file. */
            status = set_option(&options->input_file, arg, arg, "input file");
        }

        if (status != 0) {
            return -1;
        }
    }

    if (options->input_file == NULL) {
        print_error("no input file specified");
        return -1;
    }
    return 0;
}

const char *program_basename(const char *argv0) {
    const char *slash = strrchr(argv0, '/');
    return (slash != NULL) ? slash + 1 : argv0;
}

void print_usage(FILE *stream, const char *program_name) {
    fprintf(stream,
            "Usage:\n"
            "  %s [-v] <input.c>\n"
            "  %s -i <input.c> [-o <output>] [-v]\n"
            "\n"
            "Resolves #include directives, removes comments and checks variable\n"
            "names of a C source file.\n"
            "\n"
            "Options:\n"
            "  -i, --in <file>    input C file (required)\n"
            "  -o, --out <file>   output file (default: stdout)\n"
            "  -v, --verbose      print processing statistics to stderr\n"
            "  -h, --help         show this help and exit\n",
            program_name, program_name);
}
