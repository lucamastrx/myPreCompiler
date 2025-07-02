#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include "parse_file.h"
#include "../utils/file_utils.h"


// Trova la posizione del carattere '\n' (line feed)
// restituisce -1 se non trova \n, altrimenti ne restituisce la posizione
//  
// funziona perchè file aperto in "r", non in "rb" che altrimenti conserverebbe eventuali \r
int find_lf(char * line) {
    for (size_t i = 0; i < strlen(line); i++) {
        if (line[i] == '\0') {
            return -1;
        }
        if (line[i] == '\n') {
            return i;
        }
    }
    return -1; 
}

// Elabora una riga e restituissce il numero di riga successivo
int process_line(char *filename, int line_num, int lf_pos, char* buffer, FILE *fp, Statistics *statistics_data){
    
    static known_types kt = {0}; // struttura che contiene le regular expression utilizzate per il controllo variabili
    struct stat st;
    static regex_t include;
    regmatch_t matches[2];
    // regcomp(&include, INCLUDE_RE, REG_EXTENDED);
    if (regcomp(&include, INCLUDE_RE, REG_EXTENDED) != 0) {
        fprintf(stderr, RED "Errore nella compilazione della regex INCLUDE_RE" RESET "\n");
        return -1;
    }

    
    char *line = SAFEMALLOC(lf_pos + 1);
    
    // varibili di controllo per i commenti multilinea e per le stringhe
    static int in_multi_comments = 0;  // static per mantenere stato tra le righe
    static int in_string = 0;
        
    comments_remover(buffer, lf_pos + 1, statistics_data, &in_multi_comments, &in_string);

    // inizio include
    strncpy(line, buffer, lf_pos);
    line[lf_pos] = '\0';  // Termina la stringa
    
    if (regexec(&include, line, 2, matches, 0) == 0) {
		// gruppo1 contiene il nome del file incluso
		char gruppo1[PATH_MAX];
		regmatch_t match = matches[1];
		int len = match.rm_eo - match.rm_so;
		strncpy(gruppo1, line + match.rm_so, len);
		gruppo1[len] = '\0';

        
        

		// ottieni la directory del file corrente
		char *filename_copy = strdup(filename);  // dirname modifica la stringa
        if (!filename_copy) {
            fprintf(stderr, RED "Errore di allocazione strdup" RESET "\n");
            free(line);
            regfree(&include);
            return -1;
        }

		char *dir = dirname(filename_copy);
        if (!dir) {
            fprintf(stderr, RED "Errore nella dirname" RESET "\n");
            free(filename_copy);
            free(line);
            regfree(&include);
            return -1;
        }
        
		// costruisci percorso completo
		char nuovofile[PATH_MAX];
		int written = snprintf(nuovofile, sizeof(nuovofile)+1, "%s/%s", dir, gruppo1);
        if (written < 0 || written >= sizeof(nuovofile)) {
            fprintf(stderr, RED "Errore nella costruzione del percorso del file incluso: %s/%s" RESET "\n", dir, gruppo1);
            free(line);
            regfree(&include);
            free(filename_copy);
            return -1;
        }

        statistics_data->num_included_files+= 1;

        if (stat(nuovofile, &st) != 0) {
            perror(RED "Errore nella stat");
            fprintf(stderr, "Errore durante l'inclusione del file: %s" RESET "\n", nuovofile);
            free(line);
            regfree(&include);
            free(filename_copy);
            return -1;
        }
        size_t size = st.st_size;
		
        // ricorsione sul file incluso
		int err = parse_file(nuovofile, fp, statistics_data);
        if (err == 1) {
            fprintf(stderr, RED "Errore durante l'inclusione del file: %s" RESET "\n", nuovofile);
            free(line);
            regfree(&include);
            free(filename_copy);
            return -1; // ritorna l'errore
        }


        files_info_add(statistics_data, nuovofile, size);
        free(line);
        regfree(&include);
        free(filename_copy);
		line_num++;
        return line_num;
	}
    
    // compila ed eventualmente aggiunge nuovi types alla struttura kt
    compile_types(&kt);
    eventually_add_type(&kt, buffer, statistics_data, line_num, filename);

    statistics_data->size_output += fprintf(fp, "%.*s\n", lf_pos, buffer);
    // statistics_data->num_line_file_input = line_num;
    statistics_data->num_line_file_output += 1;
    
    // controlla le eventuali variabili presenti nella riga ed aggiorna la statistica
    find_var(&kt, buffer, lf_pos, statistics_data, filename, line_num);
    free(line);

    line_num++; // metterlo nel return non ha effetto
    
    return line_num;
}

// FUNZIONE PRINCIPALE: legge e processa un file riga per riga
int parse_file(char *filename, FILE *fp_out, Statistics *statistics_data) {
	// Apre il file in modalità lettura
    FILE * fp = fopen(filename, "r");
    if (fp == NULL) {
    	fprintf(stderr, RED "Errore apertura file: %s"RESET"\n", filename);
    	return 1;
	}
		
    // Crea una struttura per memorizzare info sul file (dimensione, ecc.)
    struct stat st;
    
    // Variabili per gestire la lettura riga per riga
    int lf_pos;
    long int offset, line_num;
    
    // Ottiene la dimensione del file usando stat
    if (stat(filename, &st) != 0) {
        perror(RED "Errore nella stat");
        fprintf(stderr, "File: %s" RESET "\n", filename);
        fclose(fp);
        return 1;
    }
    size_t size = st.st_size;


    // Alloca un buffer in memoria della stessa dimensione del file (+1 per il terminatore \0)
    char *buffer = SAFEMALLOC(size + 1);
    
    // Legge tutto il contenuto del file nel buffer
    // fread restituisce il numero di byte effettivamente letti
    size_t num_read = fread(buffer, 1, size, fp);
    if (num_read < size && ferror(fp)) {
        fprintf(stderr, RED "Errore nella lettura del file: %s " RESET "\n", filename);
        fclose(fp);
        free(buffer);
        return 1;
    }
    
    // Per sicurezza, aggiunge il terminatore di stringa \0
    buffer[num_read] = '\0';
    
    // Inizializza le variabili di controllo
    lf_pos = 0;          // posizione dell'accapo '\n'
    offset = 0;          // posizione corrente nel buffer
    line_num = 1;        // numeriamo le righe a partire da 1
    
    // Se è stato letto almeno un byte dal file
    if (num_read > 0) {
        // Cerca la posizione del primo '\n' partendo dall'inizio del buffer
        lf_pos = find_lf(buffer + offset);

        // Ciclo: continua finché trova accapo e rimane dentro il buffer
        while ((lf_pos + offset) >= 0 && (lf_pos + offset) < num_read) {
            // Elabora la riga trovata: passa filename, numero di riga, posizione del \n, 
            //      puntatore a inizio riga, file descriptor del file di output, struttura per la statistica
            long int prev_line_num = line_num;
            line_num = process_line(filename, line_num, lf_pos, buffer + offset, fp_out, statistics_data); 
            if (line_num < 0) {
                fprintf(stderr, RED "**Errore durante l'elaborazione della riga %ld del file: %s" RESET "\n", prev_line_num, filename);
                fclose(fp);
                free(buffer);
                return 1;
            }
            // Avanza nel buffer, andando alla riga successiva
            offset += lf_pos + 1;
            
            // Cerca la prossima posizione di '\n' nel buffer restante
            lf_pos = find_lf(buffer + offset);
            
            // Se non c'è più '\n', elabora l'ultima parte rimasta
            if (lf_pos < 0) {
                prev_line_num = line_num;
                line_num = process_line(filename, line_num, size, buffer + offset, fp_out, statistics_data);
                if (line_num < 0) {
                    fprintf(stderr, RED "Errore durante l'elaborazione della riga %ld del file: %s" RESET "\n", prev_line_num, filename);
                    fclose(fp);
                    free(buffer);
                    return 1;
                }
                fclose(fp);
                free(buffer);
                return 0;
            }
            statistics_data->size_input = size;
        }

        // il file ha una sola riga, senza '\n' finale
        if (lf_pos < 0) {
            line_num = process_line(filename, line_num, size, buffer + offset, fp_out, statistics_data);
            if (line_num < 0) {
                fprintf(stderr, RED "Errore durante l'elaborazione della riga 1 del file: %s" RESET "\n", filename);
                fclose(fp);
                free(buffer);
                return 1;
            }
            fclose(fp);
            free(buffer);
            return 0;
        }
        
    }
    free(buffer);
    // Chiude il file
    if (fclose(fp) != 0) {
    	fprintf(stderr, RED "Errore chiusura file: %s" RESET "\n", filename);
    	return 1;
	}
      
    return 0;
}

