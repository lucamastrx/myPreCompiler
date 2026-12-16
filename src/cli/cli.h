#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char *input_file;    // Nome file di input (obbligatorio)
    char *output_file;   // Nome file di output (NULL per stdout)
    int verbose;         // Flag per output verboso
} ProgramOptions;

/**
 * Parsa gli argomenti da riga di comando
 * @return 0 se successo, -1 se errore
 */
int parse_arguments(int argc, char *argv[], ProgramOptions *options);

/**
 * Mostra l'help del programma
 */
void show_help(const char *program_name);

/**
 * Libera la memoria allocata nella struttura ProgramOptions
 * e azzera i puntatori per evitare dangling pointer.
 * 
 * @param options Puntatore alla struttura da pulire (può essere NULL)
 */
void cleanup_options(ProgramOptions *options);

#endif
