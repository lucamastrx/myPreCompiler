#include <stdio.h>
#include <stdlib.h>
#include "input/input_handler.h"
#include "utils/file_utils.h"
#include "statistics/statistics.h"						
#include "include/parse_file.h"							
#include "variables/check_var.h"						

// TODO i file vanno copiati, poi vanno chiusi tutti		
// TODO chiudere tutti i file


int main(int argc, char *argv[]) {
    ProgramOptions options;								// Struct per mantenere gli argomenti in input
    Statistics statistics_data = {0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL};		// Struct per mantenere le statistiche
    //FILE *p_content = NULL; 							// è buona pratica assegnare il valore NULL ad un puntatore dichiarato			
    
    // Parsing degli argomenti
    if (parse_arguments(argc, argv, &options) != 0) {
        show_help(argv[0]);
        cleanup_options(&options);
        return 1;
    }
       
    char *filename_input = options.input_file;
    char *filename_output = options.output_file;
    FILE *fd_output;
    statistics_data.num_line_file_input = get_line_count(filename_input);

    if (filename_output == NULL) {
    	fd_output = stdout;
    } else {
    	fd_output = fopen(filename_output, "w+");
    	if (validate_opened_file(fd_output, false, true, false, false) == NULL) {
    		fprintf(stderr, "Validazione file fallita");
    		cleanup_stat(&statistics_data);
        	cleanup_options(&options);
        	return 1;
    	}
    }
    
    // a partire de filename_input legge i file e li processa simulando anche un include    
    if (parse_file(filename_input, fd_output, &statistics_data) == 1) {
    	cleanup_stat(&statistics_data);
        cleanup_options(&options);
        return 1;
    }

    
    if (options.verbose == 1) {
        statistics_print(&statistics_data);
    }
	
	
	
	// ----------------------------------------------------------------------------------------------------------------------------//
	
	/*
	// Apre il file in input in modalità lettura binaria (ci serve per fare la copy)		
	p_content = fopen(options.input_file, "rb");
    if (p_content == NULL) {
        perror("Errore nell'apertura del file");
        cleanup_options(&options);
        return 1;
    }
    
    // Verifica che il file in input esista e sia leggibile, NON scrivibile, non vuoto	
    p_content = validate_opened_file(p_content, true, false, false, true); 
    if (p_content == NULL) {
        perror("Validazione file fallita");
        cleanup_options(&options);
        return 1;
    }   
    
    // Copia il file per evitare modifiche indesiderate al file originale. il nome del file è nomeOriginale.estensOriginale_copy
    // Chiude il file originale.
    p_content = copy_file_from_fp_and_close_original(p_content, aggiungi_copy(options.input_file), "r+");
    if (p_content == NULL) {
        perror("Errore nella copia del file");
        cleanup_options(&options);
        return 1;
    }
    
    // Verifica che il file di copia sia stato aperto correttamente in modalità "r+"
	if (validate_opened_file(p_content, true, true, false, true) == NULL) {
		perror("Il file di copia non è valido per lettura e scrittura");
		cleanup_options(&options);
		return 1;
	}
    
    
    // Passa gli argomenti parsati alla funzione che trova tutti i file da includere
	
	
	
	// TODO remove_comments(fileInInput, &statistics_data);
	*/
    
    // Libera memoria allocata
    cleanup_stat(&statistics_data);
	cleanup_options(&options);
    return 0;
}




