#include <stdio.h>
#include <stdlib.h>
#include "input/input_handler.h"
#include "utils/file_utils.h"
#include "statistics/stat.h"
														// TODO i file vanno copiati, poi vanno chiusi tutti		
														// TODO chiudere tutti i file

int main(int argc, char *argv[]) {
    ProgramOptions options;			// Struct per mantenere gli argomenti in input
    Statistiche stat;				// Struct per mantenere le statistiche
    stat.numero_righe_eliminate = 0;
    FILE *p_content = NULL; 		// è buona pratica assegnare il valore NULL ad un puntatore dichiarato			
    
    // Parsing degli argomenti
    if (parse_arguments(argc, argv, &options) != 0) {
        show_help(argv[0]);
        cleanup_options(&options);
        return 1;
    }
	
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
	// TODO
	
	
	
	// TODO remove_comments(fileInInput, &stat);
	
    
    // Libera memoria allocata
	cleanup_options(&options);
    return 0;
}




