/**
 * @file declaration_checker.h
 * @brief Detection of variable declarations and validation of their names.
 *
 * Declarations are recognized with POSIX regular expressions: this is a
 * heuristic, line-based analysis, not a full C parser. Types introduced
 * with typedef/struct are learned while scanning, so that later
 * declarations using them are recognized too.
 */
#ifndef DECLARATION_CHECKER_H
#define DECLARATION_CHECKER_H

#include <regex.h>

#include "statistics/statistics.h"

/** @brief Compiled regular expressions plus the user-defined types seen so far. */
typedef struct {
    char *user_types;          /**< "|Type1|Type2..." alternatives learned from typedef/struct. */
    regex_t declaration_re;    /**< A declaration: type keywords followed by names. */
    regex_t typedef_re;        /**< typedef <type> <name>; */
    regex_t struct_re;         /**< struct <tag> { */
    regex_t typedef_struct_re; /**< [typedef] struct <tag> { ... } <name>; */
} DeclarationChecker;

/** @brief Compiles the regular expressions used by the checker. */
void checker_init(DeclarationChecker *checker);

/** @brief Releases every resource owned by @p checker. */
void checker_free(DeclarationChecker *checker);

/**
 * @brief Learns the types defined by a typedef/struct starting on this line.
 *
 * Names of struct tags and typedef'd structs are validated and counted.
 *
 * @param line          the current line (NUL-terminated, comments removed)
 * @param rest_of_file  the text from the start of this line to the end of
 *                      the file, used for definitions spanning several lines
 */
void checker_learn_types(DeclarationChecker *checker, const char *line, const char *rest_of_file,
                         Statistics *stats, const char *filename, int line_number);

/**
 * @brief Finds the variables declared on @p line and validates their names.
 *
 * Every declared variable is counted; invalid names are recorded in
 * @p stats together with @p filename and @p line_number.
 */
void checker_check_line(DeclarationChecker *checker, const char *line, Statistics *stats,
                        const char *filename, int line_number);

#endif /* DECLARATION_CHECKER_H */
