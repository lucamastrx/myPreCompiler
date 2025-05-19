#include "comments_remover.h"

int comments_remover(char *line, int length, Statistics *statistics_data, int *in_multiline_comment, int *in_string) {


    int comment_line = 0;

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
            comment_line = 1;
            if (c == '*' && next == '/') {
                line[i] = line[i + 1] = ' ';
                *in_multiline_comment = 0;
                i++; // salta '/'
            } else if (c != '\n') {
                line[i] = ' ';
            }
            continue;
        }

        // Commento singola riga: //
        if (c == '/' && next == '/') {
            comment_line = 1;
            for (int j = i; j < length; j++) {
                if (line[j] != '\n') {
                    line[j] = ' ';
                }
            }
            break;
        }

        // Inizio commento multi-riga: /*
        if (c == '/' && next == '*') {
            comment_line = 1;
            line[i] = line[i + 1] = ' ';
            *in_multiline_comment = 1;
            i++; // salta '*'
        }
    }

    // Se è stata trovata una qualsiasi forma di commento nella riga, incrementa il contatore
    if (comment_line) {
        statistics_data->num_deleted_lines += 1;
    }

    return 0;
}