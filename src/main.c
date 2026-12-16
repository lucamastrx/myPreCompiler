#include <stdio.h>
#include <stdlib.h>
#include "cli/cli.h"
#include "utils/utils.h"
#include "statistics/statistics.h"						
#include "preprocessor/preprocessor.h"							
#include "declarations/declaration_checker.h"						


int main(int argc, char *argv[]) { 
    ProgramOptions options;								// Struct per mantenere gli argomenti in input
    Statistics statistics_data = {0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL};		// Struct per mantenere le statistiche
    
    // Parsing degli argomenti
    if (parse_arguments(argc, argv, &options) != 0) {
        show_help(argv[0]);
        cleanup_options(&options);
        return 1;
    }
       
    char *filename_input = options.input_file;
    char *filename_output = options.output_file;
    FILE *fp_output;
    statistics_data.num_line_file_input = get_line_count(filename_input);
    if (statistics_data.num_line_file_input < 0) {
        fprintf(stderr, RED "Errore: file %s non leggibile o assente" RESET "\n", filename_input);
        cleanup_stat(&statistics_data);
        cleanup_options(&options);
        return 1;
    }

    if (filename_output == NULL) {
    	fp_output = stdout;
    } else {
    	fp_output = fopen(filename_output, "w+");
        if (fp_output == NULL) {
            fprintf(stderr, RED "Errore nell'apertura del file di output" RESET "\n");
            cleanup_stat(&statistics_data);
            cleanup_options(&options);
            return 1;
        }
    }
    
    // Effettua il parsing del file di input
    if (include_func(filename_input, fp_output, &statistics_data) == 1) {
    	cleanup_stat(&statistics_data);
        cleanup_options(&options);
        return 1;
    }
    
    if (options.verbose == 1) {
        statistics_print(&statistics_data);
    }
	
    // Libera memoria allocata
    cleanup_stat(&statistics_data);
	cleanup_options(&options);
    return 0;
}




