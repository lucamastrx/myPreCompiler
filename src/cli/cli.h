/**
 * @file cli.h
 * @brief Command-line argument parsing.
 */
#ifndef CLI_H
#define CLI_H

#include <stdbool.h>
#include <stdio.h>

/** @brief Options selected on the command line. */
typedef struct {
    const char *input_file;  /**< C source to process (required). */
    const char *output_file; /**< Destination file, NULL means stdout. */
    bool verbose;            /**< Print processing statistics to stderr. */
    bool show_help;          /**< -h / --help was requested. */
} ProgramOptions;

/**
 * @brief Parses argv into @p options.
 *
 * Accepted forms:
 *   myPreCompiler [-v] <input.c>
 *   myPreCompiler -i <input.c> [-o <output>] [-v]
 *   myPreCompiler --in=<input.c> [--out=<output>] [--verbose]
 *
 * The strings stored in @p options point into argv: nothing to free.
 *
 * @return 0 on success, -1 on invalid arguments (an error is printed).
 */
int parse_arguments(int argc, char *argv[], ProgramOptions *options);

/** @brief Prints the usage message to @p stream. */
void print_usage(FILE *stream, const char *program_name);

/** @brief Returns the last path component of argv[0] (e.g. "myPreCompiler"). */
const char *program_basename(const char *argv0);

#endif /* CLI_H */
