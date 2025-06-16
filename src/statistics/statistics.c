#include "statistics.h"
#include "../utils/file_utils.h"

// funzione per aggiungere un errore alla lista
void errors_add(Statistics *statistics_data, int line, const char *filename){
    Errors *p = statistics_data->errors_list; // puntatore alla lista degli errori
    
    // alloca la memoria per il nuovo errore
    Errors *new = malloc(sizeof(Errors));
    if (new==NULL) exit(1);
    new->name = malloc(strlen(filename)+1);
    if (new->name==NULL) exit(1);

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

// funzione per aggiungere un file conle respiettive informazioni alla lista
void files_info_add(Statistics *statistics_data, const char *filename, size_t size){
    Fileinfo *p = statistics_data->files_info; // puntatore alla lista degli errori
    
    // alloca la memoria per il nuovo errore
    Fileinfo *new = malloc(sizeof(Fileinfo));
    if (new==NULL) exit(1);
    new->name = malloc(strlen(filename)+1);
    if (new->name==NULL) exit(1);
    int num_line = get_line_count(filename);
    // copia nel nuovo errore i riferimenti di filename e riga
    strcpy(new->name, filename);
    new->num_line = num_line;
    new->size = size;
    new->fi = NULL;

    // aggiunge il nuovo errore alla coda della lista errors_list
    if (statistics_data->files_info == NULL) {
        // se la lista è vuota aggiunge il nuovo valore
        statistics_data->files_info = new;
    } else {
        // cerca l'ultimo elemento della coda e ci aggiunge il nuovo valore
        while (p->fi != NULL) {
            p = p->fi;
        }
        p->fi = new;
    }
}

// stampa a video le statistiche sulle variabili controllate
void statistics_print(Statistics *statistics_data) {
    Errors *head_e; // primo errore nella lista
    Fileinfo *head_fi; // primo file della lista
    head_e = statistics_data->errors_list;
    head_fi = statistics_data->files_info;
    
    fprintf(stderr, "Variabili controllate: %d\n", statistics_data->totals);
    fprintf(stderr, "Variabili sbagliate: %d\n", statistics_data->total_errors);
    fprintf(stderr, "Numero di righe di commento eliminate: %d\n", statistics_data->num_deleted_lines);
    fprintf(stderr, "Numero di file inclusi: %d\n", statistics_data->num_included_files);
    fprintf(stderr, "Numero di righe del file input: %d\n", statistics_data->num_line_file_input);
    fprintf(stderr, "Dimensione del file di input: %zu\n", statistics_data->size_input);
    fprintf(stderr, "Numero di righe del file output: %d\n", statistics_data->num_line_file_output);
    fprintf(stderr, "Dimensione del file di output: %zu\n", statistics_data->size_output);
    
    while (head_e != NULL) {
        fprintf(stderr, "\t errore in %s riga %d\n", head_e->name, head_e->line);
        // passa all'errore successivo    
        head_e = head_e->e;
    }
    while (head_fi != NULL) {
        fprintf(stderr, "file incluso: %s; numero di righe: %d; dimensione: %zu\n", head_fi->name, head_fi->num_line, head_fi->size);
        // passa al file successivo    
        head_fi = head_fi->fi;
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
