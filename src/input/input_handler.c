#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "input_handler.h"

int parse_arguments(int argc, char *argv[], ProgramOptions *options) {
    // Inizializzazione con valori di default
    options->input_file = NULL;
    options->output_file = NULL;
    options->verbose = 0;

    // Caso 1: solo nome file (senza opzioni)
    if (argc == 2 && argv[1][0] != '-') {
        options->input_file = strdup(argv[1]);
        return 0;
    }

    // Parsing delle opzioni
    for (int i = 1; i < argc; i++) {
        // Opzione -i o --in
        if (strcmp(argv[i], "-i") == 0 || strcmp(argv[i], "--in") == 0) {
            if (++i >= argc) return -1;  // Manca il valore
            options->input_file = strdup(argv[i]);
        }
        // Opzione --in=value
        else if (strncmp(argv[i], "--in=", 5) == 0) {
            options->input_file = strdup(argv[i] + 5);
        }
        // Opzione -o o --out
        else if (strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--out") == 0) {
            if (++i >= argc) return -1;  // Manca il valore
            options->output_file = strdup(argv[i]);
        }
        // Opzione --out=value
        else if (strncmp(argv[i], "--out=", 6) == 0) {
            options->output_file = strdup(argv[i] + 6);
        }
        // Opzione verbose
        else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0) {
            options->verbose = 1;
        }
        // Argomento non riconosciuto
        else {
            return -1;
        }
    }

    // Verifica che l'input sia stato specificato
    return (options->input_file != NULL) ? 0 : -1;
}

void show_help(const char *program_name) {
    fprintf(stderr, "Utilizzo:\n");
    fprintf(stderr, "  %s <file_input>\n", program_name);
    fprintf(stderr, "  %s -i <file_input> [-o <file_output>] [-v]\n", program_name);
    fprintf(stderr, "\nOpzioni:\n");
    fprintf(stderr, "  -i, --in <file>    Specifica il file di input (obbligatorio)\n");
    fprintf(stderr, "  -o, --out <file>   Specifica il file di output (stdout se omesso)\n");
    fprintf(stderr, "  -v, --verbose      Attiva output verboso con statistiche\n");
}

void cleanup_options(ProgramOptions *options) {
    // 1. Controllo se il puntatore alla struttura è valido
    if (options == NULL) {
        return;  // Niente da liberare
    }

    // 2. Libera input_file se allocato e azzera il puntatore
    if (options->input_file != NULL) {
        free(options->input_file);
        options->input_file = NULL;  // Evita dangling pointer
    }

    // 3. Libera output_file se allocato e azzera il puntatore
    if (options->output_file != NULL) {
        free(options->output_file);
        options->output_file = NULL;  // Evita dangling pointer
    }

    // 4. Resetta il campo verbose
    options->verbose = 0;
}

