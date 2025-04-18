#include "file_utils.h"
#include <stdio.h>
#include <stdlib.h>

static bool file_exists(const char *filename) {
    if (filename == NULL || filename[0] == '\0') {
        fprintf(stderr, "Errore: nome file non valido\n");
        return false;
    }

    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Errore apertura file (verifica esistenza)");
        return false;
    }

    fclose(file);
    return true;
}

static bool file_is_nonempty(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Errore apertura file per verifica non-vuoto");
        return false;
    }

    int c = fgetc(file);
    fclose(file);
    return c != EOF;
}

static bool file_is_writable(const char *filename) {
    FILE *file = fopen(filename, "a");
    if (!file) {
        perror("Errore apertura file per scrittura");
        return false;
    }

    if (fputc('\0', file) == EOF) {
        perror("Errore scrittura su file");
        fclose(file);
        return false;
    }

    // Non lasciamo il file modificato
    fflush(file);
    fseek(file, -1, SEEK_END);
    ftruncate(fileno(file), ftell(file));

    fclose(file);
    return true;
}

bool validate_file(const char *filename, bool require_read, bool require_write, bool require_nonempty) {
    if (!file_exists(filename)) return false;

    if (require_read) {
        FILE *file = fopen(filename, "r");
        if (!file) {
            perror("Errore apertura file per lettura");
            return false;
        }
        fclose(file);
    }

    if (require_write) {
        if (!file_is_writable(filename)) return false;
    }

    if (require_nonempty) {
        if (!file_is_nonempty(filename)) {
            fprintf(stderr, "Errore: file vuoto\n");
            return false;
        }
    }

    return true;
}

