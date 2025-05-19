#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "statistics.h"


// funzione per aggiungere un errore alla lista
void statistics_add(Statistics *statistics_data, int line, const char *filename){
    Errors *p = statistics_data->errors_list; // puntatore alla lista degli errori
    
    // alloca la memoria per il nuovo errore
    Errors *new = malloc(sizeof(Errors));
    new->name = malloc(strlen(filename)+1);

    // copia nel nuovo errore i riferimenti di filename e riga
    strcpy(new->name, filename);
    new->line = line;
    new->e = NULL;

    // aggiunge il nuovo errore alla coda della lista errors_list
    if (statistics_data->errors_list == NULL) {
        // se la lista è vuota aggiunge il nuovo valore
        statistics_data->errors_list = new;
    } else {
        // cerca l'ultimo elemento della coda e ci aggiunge il nuovo valore
        while (p->e != NULL) {
            p = p->e;
        }
        p->e = new;        
    }
}

// stampa a video le statistiche sulle variabili controllate
void statistics_print(Statistics *statistics_data) {
    Errors *head; // primo errore nella lista
    head = statistics_data->errors_list;
    
    fprintf(stderr, "Variabili controllate: %d\n", statistics_data->totals);
    fprintf(stderr, "Variabili sbagliate: %d\n", statistics_data->total_errors);
    fprintf(stderr, "Numero di righe di commento eliminate: %d\n", statistics_data->num_deleted_lines);
    fprintf(stderr, "Numero di file inclusi: %d\n", statistics_data->num_included_files);
    fprintf(stderr, "Numero di righe del file input: %d\n", statistics_data->num_line_file_input);
    
    while (head != NULL) {
        fprintf(stderr, "\t errore in %s riga %d\n", head->name, head->line);
        // passa all'errore successivo    
        head = head->e;
    }
}

void cleanup_stat(Statistics *statistics_data) {
    // Controllo se il puntatore alla struttura è valido
    if (statistics_data == NULL) {
        return;
    }

    Errors *current = statistics_data->errors_list;

    // scorro tutta la lista
    while (current != NULL) {
        Errors *next = current->e;

        // libera la stringa name se allocata
        free(current->name); // ok anche se è NULL

        // libera il nodo corrente
        free(current);

        // passa al prossimo nodo
        current = next;
    }

    // azzera il puntatore alla lista e i campi numerici
    statistics_data->errors_list = NULL;
    statistics_data->totals = 0;
    statistics_data->total_errors = 0;
    statistics_data->num_included_files = 0;
    statistics_data->num_deleted_lines = 0;
}
