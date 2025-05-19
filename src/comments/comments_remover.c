#include "comments_remover.h"

int comments_remover(char *line, int length, Statistics *statistics_data, int *in_multiline_comment, int *in_string) {

    for (int i = 0; i < length; i++) {
        char c = line[i];
        char next = (i + 1 < length) ? line[i + 1] : '\0';

        // Gestione stringhe: ignorare commenti dentro virgolette
        if (c == '"' && (i == 0 || line[i - 1] != '\\')) {
            *in_string = !(*in_string);
        }

        if (*in_string) {
            continue;
        }

        // Se già dentro commento multi-riga
        if (*in_multiline_comment) {
            if (c == '*' && next == '/') {
                line[i] = line[i + 1] = ' ';
                *in_multiline_comment = 0;
                i++; // salta '/'
            } else if (c != '\n') {
                line[i] = ' ';
            }
            statistics_data -> num_deleted_lines += 1;
            continue;
        }

        // Commento singola riga: //
        if (c == '/' && next == '/') {
            for (int j = i; j < length; j++) {
                if (line[j] != '\n') {
                    line[j] = ' ';
                }
            }
            statistics_data -> num_deleted_lines += 1;
            break;
        }

        // Inizio commento multi-riga: /*
        if (c == '/' && next == '*') {
            line[i] = line[i + 1] = ' ';
            *in_multiline_comment = 1;
            statistics_data -> num_deleted_lines += 1;
            i++; // salta '*'
        }
    }

    return 0;
}