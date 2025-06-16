#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include <linux/limits.h>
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
int process_line(char *filename, int line_num, int lf_pos, char* buffer, FILE *fd, Statistics *statistics_data){
    
    static known_types kt = {0}; // struttura che contiene le regular expression utilizzate per il controllo variabili
    struct stat st;
    int num_line = 17; // potremmo usare la funz in file_utils, ma ritorna size_t
    static regex_t include;
    regmatch_t matches[2];
    regcomp(&include, INCLUDE_RE, REG_EXTENDED);
    
    char *line = malloc(lf_pos + 1);
    if (line==NULL) exit(1);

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
		char *dir = dirname(filename_copy);

		// costruisci percorso completo
		char nuovofile[PATH_MAX];
		snprintf(nuovofile, sizeof(nuovofile)+1, "%s/%s", dir, gruppo1);

        statistics_data->num_included_files+= 1;
		// ricorsione sul file incluso
		parse_file(nuovofile, fd, statistics_data);

        stat(nuovofile, &st);
        size_t size = st.st_size;

        files_info_add(statistics_data, nuovofile, num_line, size);

		free(filename_copy); // libera la copia
		line_num++;
        return line_num;
	}


    
    // compila ed eventualmente aggiunge nuovi types alla struttura kt
    compile_types(&kt);
    eventually_add_type(&kt, buffer, statistics_data, line_num, filename);

    statistics_data->size_output += fprintf(fd, "%d: %.*s\n", line_num, lf_pos, buffer);
    statistics_data->num_line_file_input = line_num;
    
    // controlla le eventuali variabili presenti nella riga ed aggiorna la statistica
    find_var(&kt, buffer, lf_pos, statistics_data, filename, line_num);
    line_num++; // metterlo nel return non ha effetto
    
    return line_num;
}

// FUNZIONE PRINCIPALE: legge e processa un file riga per riga
int parse_file(char *filename, FILE *fdout, Statistics *statistics_data) {
	// Apre il file in modalità lettura
    FILE * fd = fopen(filename, "r");
    if (validate_opened_file(fd, true, false, false, false) == NULL) {
    	fprintf(stderr, "Errore apertura file: %s: ", filename);
    	perror("");
    	return 1;
	}
		
    // Crea una struttura per memorizzare info sul file (dimensione, ecc.)
    struct stat st;
    
    // Variabili per gestire la lettura riga per riga
    int lf_pos;
    long int offset, line_num;
    
    // Ottiene la dimensione del file usando stat
    stat(filename, &st);
    size_t size = st.st_size;
    
    // Alloca un buffer in memoria della stessa dimensione del file (+1 per il terminatore \0)
    char *buffer = malloc(size + 1);
    if (buffer==NULL) exit(1);

    // Legge tutto il contenuto del file nel buffer
    // fread restituisce il numero di byte effettivamente letti
    size_t num_read = fread(buffer, 1, size, fd);
    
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
            line_num = process_line(filename, line_num, lf_pos, buffer + offset, fdout, statistics_data); 
            
            // Avanza nel buffer, andando alla riga successiva
            offset += lf_pos + 1;
            
            // Cerca la prossima posizione di '\n' nel buffer restante
            lf_pos = find_lf(buffer + offset);
            
            // Se non c'è più '\n', elabora l'ultima parte rimasta
            if (lf_pos < 0) {
                line_num = process_line(filename, line_num, size, buffer + offset, fdout, statistics_data);
                fclose(fd);      // Chiude il file
                return 0;          // Esce dalla funzione
            }
            statistics_data->size_input = size;
        }
        
    }

    // Chiude il file
    if (fclose(fd) != 0) {
    	fprintf(stderr, "Errore chiusura file: %s: ", filename);
    	perror("");
    	return 1;
	}
      
    return 0;
}

