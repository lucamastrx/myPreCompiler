#include <stdio.h>
#include <stdlib.h>
#include "input/input_handler.h"
#include "utils/file_utils.h"
#include "include/include_resolver.h"					// TODO i file vanno copiati		// non includere <>
														// TODO statistiche 		// TODO chiudere tutti i file

int main(int argc, char *argv[]) {
    ProgramOptions options;
    FILE *p_content = NULL; 			// è buona pratica assegnare il valore NULL ad un puntatore dichiarato			
    
    // Parsing degli argomenti
    if (parse_arguments(argc, argv, &options) != 0) {
        show_help(argv[0]);
        cleanup_options(&options);
        return 1;
    }
    
    // Verifica che il file in input esista e sia leggibile, scrivibile, non vuoto						// TODO controllare anche i futurui file .h
    if (!validate_file(options.input_file, true, true, true)) {
    	fprintf(stderr, "Validazione file fallita\n");
    	cleanup_options(&options);
        return 1;
    }
	
	// Apre il file in input		
	p_content = fopen(options.input_file, "r+");
	
	// Controllo se l'apertura è riuscita
    if (p_content == NULL) {
        perror("Errore nell'apertura del file");
        cleanup_options(&options);
        return 1;
    }    
    
    // Passa gli argomenti parsati alla funzione che trova tutti i file da includere
	if (find_all_files_to_include() != 0) {			// TODO
		cleanup_options(&options);
        return 1;  
	}
    
    // chiudere il file in input
    fclose(p_content);
    
    // Libera memoria allocata per le opzioni
	cleanup_options(&options);
    return 0;
}












