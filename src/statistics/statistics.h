/**
 * @file statistics.h
 * @brief Processing statistics collected while preprocessing a file.
 */
#ifndef STATISTICS_H
#define STATISTICS_H

#include <stddef.h>
#include <stdio.h>

/** @brief An invalid variable name found in a source file. */
typedef struct IdentifierError {
    char *filename;               /**< File containing the declaration. */
    int line;                     /**< 1-based line number. */
    char *identifier;             /**< The offending name. */
    const char *reason;           /**< Human-readable reason (static string). */
    struct IdentifierError *next;
} IdentifierError;

/** @brief A file pulled in by an #include directive. */
typedef struct IncludedFile {
    char *path;
    int lines; /**< Line count before processing. */
    long size; /**< Size in bytes before processing. */
    struct IncludedFile *next;
} IncludedFile;

/** @brief All statistics reported with --verbose. */
typedef struct {
    int checked_variables;      /**< Declared variables that were checked. */
    int invalid_variables;      /**< Variables with an invalid name. */
    int removed_comment_lines;  /**< Lines that contained a comment. */
    int included_file_count;    /**< Number of #include directives resolved. */

    const char *input_path;     /**< Input file (before processing). */
    int input_lines;
    long input_size;

    int output_lines;           /**< Output (after processing). */
    long output_size;

    IdentifierError *errors;    /**< Invalid identifiers, in discovery order. */
    IdentifierError *errors_tail;
    IncludedFile *included_files;
    IncludedFile *included_tail;
} Statistics;

/** @brief Initializes @p stats with zero counters and empty lists. */
void statistics_init(Statistics *stats);

/** @brief Records an invalid identifier found at @p filename:@p line. */
void statistics_add_error(Statistics *stats, const char *filename, int line,
                          const char *identifier, const char *reason);

/** @brief Records an included file together with its original size. */
void statistics_add_included_file(Statistics *stats, const char *path, int lines, long size);

/** @brief Prints a human-readable report to @p stream. */
void statistics_print(const Statistics *stats, FILE *stream);

/** @brief Releases every list owned by @p stats. */
void statistics_free(Statistics *stats);

#endif /* STATISTICS_H */
