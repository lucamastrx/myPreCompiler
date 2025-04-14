/*
int main() { // input ...
	// include
	// elimino i commenti
	// controllo variabili
	// file di output
	// statistiche
}
--------------------------------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include "input/input_handler.h"

/**
 * Funzione che processa il file (DA IMPLEMENTARE)
 */
void process_file(FILE *input, FILE *output, int verbose) {
    // ESEMPIO: semplice copia del file
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), input)) {
        fputs(buffer, output);
    }
    
    // Se verbose, stampa statistiche
    if (verbose) {
        fprintf(stderr, "Elaborazione completata\n");
    }
}

int main(int argc, char *argv[]) {
    ProgramOptions options;
    
    // Parsing degli argomenti
    if (parse_arguments(argc, argv, &options) != 0) {
        show_help(argv[0]);
        return 1;
    }

    // Apertura file di input
    FILE *input = fopen(options.input_file, "r");
    if (!input) {
        perror("Errore apertura file di input");
        cleanup_options(&options);
        return 1;
    }

    // Apertura file di output (se specificato)
    FILE *output = options.output_file ? fopen(options.output_file, "w") : stdout;
    if (!output) {
        perror("Errore apertura file di output");
        fclose(input);
        cleanup_options(&options);
        return 1;
    }

    // Elaborazione principale
    process_file(input, output, options.verbose);

    // Pulizia e chiusura
    fclose(input);
    if (output != stdout) fclose(output);
    cleanup_options(&options);
    
    return 0;
}
