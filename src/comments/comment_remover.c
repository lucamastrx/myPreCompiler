#include "comment_remover.h"

bool remove_comments(char *line, size_t length, CommentState *state) {
    bool had_comment = false;
    char open_quote = '\0'; /* '"' or '\'' while inside a literal */

    for (size_t i = 0; i < length; i++) {
        char current = line[i];
        char next = (i + 1 < length) ? line[i + 1] : '\0';

        /* Inside a block comment: blank everything up to the closing marker. */
        if (state->in_block_comment) {
            had_comment = true;
            if (current == '*' && next == '/') {
                line[i] = line[i + 1] = ' ';
                state->in_block_comment = false;
                i++;
            } else {
                line[i] = ' ';
            }
            continue;
        }

        /* Inside a string or character literal: comment markers are text. */
        if (open_quote != '\0') {
            if (current == '\\') {
                i++; /* skip the escaped character */
            } else if (current == open_quote) {
                open_quote = '\0';
            }
            continue;
        }

        if (current == '"' || current == '\'') {
            open_quote = current;
        } else if (current == '/' && next == '/') {
            /* Line comment: blank the rest of the line. */
            for (size_t j = i; j < length; j++) {
                line[j] = ' ';
            }
            return true;
        } else if (current == '/' && next == '*') {
            line[i] = line[i + 1] = ' ';
            state->in_block_comment = true;
            had_comment = true;
            i++;
        }
    }

    return had_comment;
}
