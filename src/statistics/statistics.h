#ifndef STATISTICS_H
#define STATISTICS_H

/*  @brief è la struttura contenente i riferimenti a una variabile errata
*/
typedef struct _errors {
    char *name;         // nome file
    int line;          // numero riga
    struct _errors *e;  // puntatore al prossimo errore
} Errors;

// TODO altra struct tipo errors che contiene nomi file e rispettivi size 
typedef struct _fileinfo {
    char *name;
    int num_line;
    size_t size;
    struct _fileinfo *fi;
} Fileinfo;

/*  @brief è la struttura contenente la statistica di tutte le variabili esaminate 
 *  e i riferimenti agli eventuali errori
 */
typedef struct {
    int totals;
    int total_errors;
    int num_included_files;
    int num_line_file_input;
    int num_deleted_lines;
    Errors *errors_list;
    Fileinfo *file_info;
} Statistics;

/*  @brief Aggiunge un errore per il file `filename` e riga `line` alla struttura `statistics_data`
 *  @param statistics_data è la struttura che contiene la statistica sui file esaminati, 
 *          con il totale delle variabili esaminate e il totale di quelle sbagliate
 *  @param line è il numero di riga dove si è presentato l'errore
 *  @param filename è il nome del file contente l'errore
 */
void statistics_add(Statistics *statistics_data, int line, const char *filename);

/*  @brief stampa su stderr la statistica (`statistics_data`) delle varibili contenute nei file esaminati
 *  @param statistics_data 
 */
 void statistics_print(Statistics *statistics_data);


/*  @brief Libera la memoria allocata nella struttura ProgramOptions
 *  e azzera i puntatori per evitare dangling pointer.
 *  @param statistics_data punstatore alla struttura da pulire
 */
 void cleanup_stat(Statistics *statistics_data);

#endif
