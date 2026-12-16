/**
 * @file utils.h
 * @brief Shared helpers: checked allocation, file inspection, regex
 *        compilation and colored diagnostics.
 */
#ifndef UTILS_H
#define UTILS_H

#include <regex.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

/* ANSI escape sequences. Use them through color(), which disables them
 * when the output is not a terminal or when NO_COLOR is set. */
#define ANSI_RED   "\x1b[31m"
#define ANSI_GREEN "\x1b[32m"
#define ANSI_MAGENTA "\x1b[35m"
#define ANSI_BOLD  "\x1b[1m"
#define ANSI_RESET "\x1b[0m"

/**
 * @brief malloc() wrapper that aborts the program when memory runs out.
 *
 * Use it through the SAFE_MALLOC macro, which records the call site.
 */
void *safe_malloc(size_t size, const char *file, int line);
#define SAFE_MALLOC(size) safe_malloc((size), __FILE__, __LINE__)

/**
 * @brief Returns a heap-allocated copy of the first @p length bytes of
 *        @p src, always NUL-terminated. Aborts when memory runs out.
 */
char *safe_strndup(const char *src, size_t length, const char *file, int line);
#define SAFE_STRNDUP(src, length) safe_strndup((src), (length), __FILE__, __LINE__)
#define SAFE_STRDUP(src) safe_strndup((src), strlen(src), __FILE__, __LINE__)

/**
 * @brief Returns @p ansi_code when colored output is enabled for
 *        @p stream, an empty string otherwise.
 */
const char *color(FILE *stream, const char *ansi_code);

/** @brief Prints "error: <message>" to stderr (printf-style). */
void print_error(const char *format, ...) __attribute__((format(printf, 1, 2)));

/** @brief Prints "warning: <message>" to stderr (printf-style). */
void print_warning(const char *format, ...) __attribute__((format(printf, 1, 2)));

/**
 * @brief Counts the lines of a file. A final line without a trailing
 *        newline is counted; an empty file has 0 lines.
 * @return the number of lines, or -1 if the file cannot be read.
 */
int count_lines(const char *path);

/**
 * @brief Returns the size of a file in bytes, or -1 on error (errno is set).
 */
long file_size(const char *path);

/**
 * @brief Compiles an extended regular expression. Patterns are constants
 *        of this program, so a failure is a bug: the program aborts.
 */
void compile_regex(regex_t *regex, const char *pattern);

#endif /* UTILS_H */
