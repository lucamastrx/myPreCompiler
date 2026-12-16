/**
 * @file comment_remover.h
 * @brief Removal of C comments, one line at a time.
 */
#ifndef COMMENT_REMOVER_H
#define COMMENT_REMOVER_H

#include <stdbool.h>
#include <stddef.h>

/** @brief State that must survive between consecutive lines of a file. */
typedef struct {
    bool in_block_comment; /**< Inside a block comment opened on a previous line. */
    int opened_at_line;    /**< Line where that comment started (kept by the caller). */
} CommentState;

/**
 * @brief Blanks out every comment in @p line, in place.
 *
 * Comment characters are replaced by spaces so that the column of the
 * remaining code does not change. Both line comments and block comments
 * (also spanning several lines, tracked through @p state) are handled.
 * Comment markers inside string and character literals are ignored.
 *
 * @param line    the line to clean (not necessarily NUL-terminated)
 * @param length  number of characters in @p line, newline excluded
 * @param state   comment state carried over from the previous line
 * @return true if the line contained (part of) a comment.
 */
bool remove_comments(char *line, size_t length, CommentState *state);

#endif /* COMMENT_REMOVER_H */
