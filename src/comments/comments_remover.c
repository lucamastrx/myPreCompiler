#include "comments_remover.h"
#include <stdio.h>
#include <stdlib.h>


int remove_comments(FILE *input, Statistiche *stat) {
    if (!input) return -1;

    int c, next;
    int in_string = 0;
    int in_char = 0;
    int in_single_comment = 0;
    int in_multi_comment = 0;
    int deleted_lines = 0;
    long pos;

    while ((c = fgetc(input)) != EOF) {
        pos = ftell(input); // Posizione DOPO aver letto c

        if (in_string) {
            if (c == '\\') {
                fgetc(input); // Salta escape
            } else if (c == '"') {
                in_string = 0;
            }
        } else if (in_char) {
            if (c == '\\') {
                fgetc(input); // Salta escape
            } else if (c == '\'') {
                in_char = 0;
            }
        } else if (in_single_comment) {
            // Sostituisci ogni carattere con spazio fino a newline
            if (c == '\n') {
                deleted_lines++;
                in_single_comment = 0;
                continue;
            }
            fseek(input, pos - 1, SEEK_SET);
            fputc(' ', input);
            fseek(input, pos, SEEK_SET);
        } else if (in_multi_comment) {
            if (c == '\n') {
                deleted_lines++;
                in_single_comment = 0;
                continue;
            }
            fseek(input, pos - 1, SEEK_SET);
            fputc(' ', input);
            fseek(input, pos, SEEK_SET);
            if (c == '*') {
                next = fgetc(input);
                pos = ftell(input);
                if (next == '/') {
                    fseek(input, pos - 1, SEEK_SET);
                    fputc(' ', input);
                    fseek(input, pos, SEEK_SET);
                    in_multi_comment = 0;
                    deleted_lines++;
                } else {
                    fseek(input, pos - 1, SEEK_SET); // Torna indietro per continuare da next
                }
            } else if (c == '\n') {
                deleted_lines++;
            }
        } else {

            if (c == '"') {
                in_string = 1;
            } else if (c == '\'') {
                in_char = 1;
            } else if (c == '/') {
                next = fgetc(input);
                pos = ftell(input);

                if (next == '/') {
                    // Sostituisci i due caratteri precedenti con spazi
                    fseek(input, pos - 2, SEEK_SET);
                    fputc(' ', input);
                    fputc(' ', input);
                    fseek(input, pos, SEEK_SET);
                    in_single_comment = 1;
                } else if (next == '*') {
                    fseek(input, pos - 2, SEEK_SET);
                    fputc(' ', input);
                    fputc(' ', input);
                    fseek(input, pos, SEEK_SET);
                    in_multi_comment = 1;
                } else {
                    // Non è un commento, scrivi entrambi i caratteri come spazi NO
                    // Devi solo tornare indietro di uno e continuare
                    fseek(input, pos - 1, SEEK_SET);
                }
            }
        }
    }

    rewind(input);

    stat->numero_righe_eliminate += deleted_lines;
    return 0;
}


