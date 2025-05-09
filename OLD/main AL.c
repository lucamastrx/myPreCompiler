#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "statistics/stat.h"
#include "comments/comments_remover.h"

#define MAX_VISITATI 100

// Controlla se un file è già stato elaborato
int gia_visitato(const char *filename, int num_visitati, char *visitati[]) {
    for (int i = 0; i < num_visitati; i++) {
        if (strcmp(visitati[i], filename) == 0)
            return 1;
    }
    return 0;
}

// Aggiunge un file all'elenco di quelli visitati
void aggiungi_visitato(const char *filename, int *num_visitati, char *visitati[]) {
    if (*num_visitati >= MAX_VISITATI) {
        fprintf(stderr, "Troppi file inclusi! Aumenta MAX_VISITATI.\n");
        exit(1);
    }
    visitati[*num_visitati] = strdup(filename);
    (*num_visitati)++;
}

// Elabora un file: rimuove i commenti, gestisce le direttive #include e scrive nel file output
void processa_file(const char *filename, FILE *output, int *num_visitati, char *visitati[], Statistiche *stat) {
    // Evita rielaborazione di file già inclusi
    if (gia_visitato(filename, *num_visitati, visitati)) return;
    aggiungi_visitato(filename, num_visitati, visitati);

    // Apre il file in sola lettura
    FILE *input = fopen(filename, "r");
    if (!input) {
        fprintf(stderr, "Errore apertura file: %s\n", filename);
        return;
    }

    // Determina la dimensione del file
    fseek(input, 0, SEEK_END);
    long size = ftell(input);
    rewind(input);

    // Alloca buffer per contenere il contenuto del file senza commenti
    char *buffer = malloc(size + 1);
    if (!buffer) {
        fprintf(stderr, "Errore allocazione buffer\n");
        fclose(input);
        return;
    }

    // Rimuove i commenti e riempie il buffer
    remove_comments(input, buffer, stat);
    fclose(input);


	const char *ptr = buffer;
	char line[1024];

	// fatta da chatGPT, serve per scorrere linea per linea
	while (*ptr != '\0') {
		const char *newline = strchr(ptr, '\n');
		size_t len = newline ? (size_t)(newline - ptr) : strlen(ptr);

		if (len >= sizeof(line)) len = sizeof(line) - 1;
		strncpy(line, ptr, len);
		line[len] = '\0';

		int tipo = 0;
		char file_incluso[256] = {0};
		char *start = strstr(line, "#include");


		if (start) {
		    if (sscanf(start, "#include \"%255[^\"]", file_incluso) == 1) {
		        tipo = 1;
		    } else if (sscanf(start, "#include <%255[^>]>", file_incluso) == 1) {
		        tipo = 2;
		    }

		    // nel caso ci sia include, costruisce il percorso del file
		    if (tipo) {
		        char percorso_completo[512];
		        strcpy(percorso_completo, filename);
		        char *last_sep = strrchr(percorso_completo, '/');
		        if (last_sep) {
		            *(last_sep + 1) = '\0';
		            strcat(percorso_completo, file_incluso);
		        } else {
		            strcpy(percorso_completo, file_incluso);
		        }

		        //RICORSIONE
		        processa_file(percorso_completo, output, num_visitati, visitati, stat);

		        // Vai alla prossima riga (senza stampare l’#include)
		        ptr = newline ? newline + 1 : ptr + len;
		        continue;
		    }
		}

		// Scrive la riga nel file di output
		fprintf(output, "%s\n", line);

		// Passa alla prossima riga
		ptr = newline ? newline + 1 : ptr + len;
	}

	free(buffer);
	return;
}

int main() {
    Statistiche stat = {0};
    char *visitati[MAX_VISITATI];
    int num_visitati = 0;

    FILE *output = fopen("output_unificato.c", "w");
    if (!output) {
        perror("Errore apertura file di output");
        return 1;
    }

    // File di partenza da elaborare
    processa_file("./test/test2/test2.c", output, &num_visitati, visitati, &stat);

    fclose(output);

    // Libera memoria allocata per i nomi dei file visitati
    for (int i = 0; i < num_visitati; i++) {
        free(visitati[i]);
    }

    printf("Righe di commento eliminate: %d\n", stat.numero_righe_eliminate);
    return EXIT_SUCCESS;
}


