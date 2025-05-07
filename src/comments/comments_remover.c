#include "comments_remover.h"
#include <stdio.h>
#include <stdlib.h>


int remove_comments(FILE *input, char *buffer, Statistics *stat) {
    if (!input || !buffer) return -1;

    fseek(input, 0, SEEK_END);
    long file_size = ftell(input);
    rewind(input);

    int c, next;
    int in_string = 0, in_char = 0;
    int in_single_comment = 0, in_multi_comment = 0;
    int deleted_lines = 0;
    long i = 0;

    while ((c = fgetc(input)) != EOF) {
        if (in_string) {
            buffer[i++] = (char)c;
            if (c == '\\') {
                buffer[i++] = (char)fgetc(input); // escaped character
            } else if (c == '"') {
                in_string = 0;
            }
        } else if (in_char) {
            buffer[i++] = (char)c;
            if (c == '\\') {
                buffer[i++] = (char)fgetc(input); // escaped character
            } else if (c == '\'') {
                in_char = 0;
            }
        } else if (in_single_comment) {
            if (c == '\n') {
                buffer[i++] = (char)c;
                in_single_comment = 0;
                deleted_lines++;
            } else {
                buffer[i++] = ' ';
            }
        } else if (in_multi_comment) {
            if (c == '*') {
                next = fgetc(input);
                if (next == '/') {
                    buffer[i++] = ' ';
                    buffer[i++] = ' ';
                    in_multi_comment = 0;
                } else {
                    buffer[i++] = ' ';
                    ungetc(next, input);
                }
            } else {
                if (c == '\n') deleted_lines++;
                if (c == '\n') {
                    buffer[i++] = '\n';
                } else {
                    buffer[i++] = ' ';
                }
            }
        } else {
            if (c == '"') {
                in_string = 1;
                buffer[i++] = (char)c;
            } else if (c == '\'') {
                in_char = 1;
                buffer[i++] = (char)c;
            } else if (c == '/') {
                next = fgetc(input);
                if (next == '/') {
                    buffer[i++] = ' ';
                    buffer[i++] = ' ';
                    in_single_comment = 1;
                } else if (next == '*') {
                    buffer[i++] = ' ';
                    buffer[i++] = ' ';
                    in_multi_comment = 1;
                } else {
                    buffer[i++] = (char)c;
                    ungetc(next, input);
                }
            } else {
                buffer[i++] = (char)c;
            }
        }
    }

    buffer[i] = '\0';

    stat->num_deleted_lines += deleted_lines;
    return 0;
}


