/**
 * @file preprocessor.h
 * @brief Core processing loop: include resolution, comment removal and
 *        variable name checking.
 */
#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H

#include <stdio.h>

#include "statistics/statistics.h"

/** Maximum nesting level of #include directives. */
#define MAX_INCLUDE_DEPTH 64

/**
 * @brief Processes @p input_path and writes the result to @p output.
 *
 * The file is read line by line:
 *   - comments are removed;
 *   - every #include "file" directive is replaced by the processed content
 *     of the included file, resolved relative to the including file
 *     (nested includes are supported, circular ones are reported);
 *   - declared variables are checked for invalid names.
 *
 * @return 0 on success, -1 on error (an error message is printed).
 */
int preprocess(const char *input_path, FILE *output, Statistics *stats);

#endif /* PREPROCESSOR_H */
