#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>
#include <errno.h>
#include <ctype.h>
#include <sys/stat.h>
#include "check_var.h"

#define V_OK 0
#define V_ERROR_SPACE -1
#define V_ERROR_NOTALNUM -2
#define V_ERROR_KEYWORD_USED -3
#define V_ERROR_START_WITH_DIGIT -4

#define V_IS_TYPEDEF 1
#define V_IS_STRUCT 2

// tutte le possibili keywords da 
// https://learn.microsoft.com/it-it/cpp/c-language/c-keywords?view=msvc-170
#define C_KEYWORDS "^(auto|break|case|char|const|continue"\
                    "|default|do|double|else|enum"\
                    "|extern|float|for|goto|if|inline|int"\
                    "|long|register|restrict|return"\
                    "|short|signed|sizeof|static|struct"\
                    "|switch|typedef|typeof|typeof_unqual"\
                    "|union|unsigned|void|volatile|while"\
                    "|_Alignas|_Alignof|_Atomic|_Bool"\
                    "|_Complex|_Generic|_Imaginary|_Noreturn"\
                    "|_Static_assert|_Thread_local)$"



/* riceve in input la variabile e 
 * controlla se la stringa passata è una variabile valida
 * cioè se rispetta le regole: 
 * 1. parola unica
 * 2. può contenere solo lettere, numeri, underscore
 * 3. non è un keyword C
 * 4. la prima lettera non è un numero
 * se si ritorna V_OK
 * altrimenti V_ERROR_...*/
int var_valid(char *var_name, Statistics *statistics_data) {
    static int compiled = 0;
    static regex_t spaces;
    static regex_t word;
    static regex_t keyword;
    size_t max_num_regex_groups = 10; // massimo numero di gruppi nelle re
    regmatch_t re_groups[max_num_regex_groups]; // contiene i matched groups

    //se non sono state ancora compilate, compila le necessarie regular expression
    if (compiled == 0) {
        compiled = 1;
        regcomp(&spaces, "\\s+", REG_EXTENDED);
        regcomp(&word, "^\\w+$", REG_EXTENDED);
        regcomp(&keyword, C_KEYWORDS, REG_EXTENDED);
    }

    // stiamo esaminando una nuova variabile, quindi viene aggiunta alla statistica
    statistics_data->totals++;
    
    // se contiene spazi
    if (!regexec(&spaces, var_name, max_num_regex_groups, re_groups, 0)) {
        statistics_data->total_errors++;
        return V_ERROR_SPACE;
    }

    // sex contiene caratteri non validi
    if (regexec(&word, var_name, max_num_regex_groups, re_groups, 0)) {
        statistics_data->total_errors++;
        return V_ERROR_NOTALNUM;
    }

    // se è una keyword
    if (!regexec(&keyword, var_name, max_num_regex_groups, re_groups, 0)) {
        statistics_data->total_errors++;
        return V_ERROR_KEYWORD_USED;
    }

    // se il primo carattere è un numero
    if (isdigit(var_name[0])){
        statistics_data->total_errors++;
        return V_ERROR_START_WITH_DIGIT;
    }

    // altrimenti è valida
    return V_OK;

}

/* Prende in input una riga di codice e cerca al suo interno una variabile
 * se la trova la passa a var_valid 
 */
void find_var(known_types *kt, char *line, int line_lenght, Statistics *statistics_data, char *filename, int line_num) {
    int end_with_a_semicolon;
    size_t max_num_regex_groups = 10;
    regmatch_t re_groups[max_num_regex_groups];
    
    // Alloca un buffer temporaneo null-terminato
    // e ci copia dentro la linea da esaminare
    char *line_copy = malloc(line_lenght + 1);
    if (!line_copy) return;
    strncpy(line_copy, line, line_lenght);
    line_copy[line_lenght] = '\0';  // Termina la stringa

    // crea due variabili che serviranno per le copie della riga per l'uso successivo di `strtok` 
    char *source;
    char *rsource = malloc(strlen(line_copy) + 1);
    char *tsource = malloc(strlen(line_copy) + 1);

    // return 0 se c'è match, REG_NOMATCH per failure 
    end_with_a_semicolon = regexec(&kt->semicolon, line_copy, max_num_regex_groups, re_groups, 0);
    
    strcpy(rsource, line_copy);

    // end_with_a_semicolon è 0 se line_copy cotiene un carattere ;    
    // FIXME: se ; in una stringa? 
    if (end_with_a_semicolon == 0) {
        source = strtok(rsource, ";");

        while (source != NULL) {
            strcpy(tsource, source);
            strcat(tsource, ";");

            if (regexec(&kt->ctypes, tsource, max_num_regex_groups, re_groups, 0) == 0) {
                // se è stata identificata una variabile il nome della variabile si trova nel gruppo 4
                for (int g = 0; g < max_num_regex_groups; g++) {
                    if (re_groups[g].rm_so == (size_t)-1)
                        break;

                    if (g == 4) {
                        char var_name[strlen(source) + 1];
                        strcpy(var_name, source);
                        var_name[re_groups[g].rm_eo] = 0;
                        if (var_valid(var_name + re_groups[g].rm_so, statistics_data) != V_OK) {
                            // se non è valida aggiunge l'errore
                            statistics_add(statistics_data, line_num, filename);
                        }
                    }
                }
            }
            source = strtok(NULL, ";");
        }
    }

    // Libera risorse
    free(line_copy);
    free(rsource);
    free(tsource);
}

// Compila tutte le regular expression utilizzate in find_var
void compile_types(known_types *kt) {
    char *complete;

    if (kt->first == NULL) {
        kt->first = malloc(strlen(FIRST_RE)+1);
        kt->last = malloc(strlen(SECOND_RE)+1);
        strcpy(kt->first, FIRST_RE);
        strcpy(kt->last, SECOND_RE);
        kt->types = malloc(1);
        strcpy(kt->types, "");
        complete = malloc(strlen(kt->first)+strlen(kt->last)+strlen(kt->types));
        complete[0] = 0;
        strcat(complete, kt->first);
        strcat(complete, kt->last);
        strcat(complete, kt->types);
        regcomp(&kt->semicolon, ";", REG_EXTENDED);
        regcomp(&kt->ctypes, complete, REG_EXTENDED);
        regcomp(&kt->typedef_re, TYPEDEF_RE, REG_EXTENDED);
        regcomp(&kt->typedef_struct_re, TYPEDEF_STRUCT_RE, REG_EXTENDED);
        regcomp(&kt->struct_re, STRUCT_RE, REG_EXTENDED);
        free(complete);
    }
}

// Ricompila le regular expression in base ai nuovi types
void update_types(known_types *kt, char *new_types) {
    char *complete;
    
    free(kt->types);

    kt->types = new_types;
    
    complete = malloc(strlen(kt->first)+strlen(kt->last)+strlen(kt->types));
    complete[0] = 0;
    strcat(complete, kt->first);
    strcat(complete, kt->types);
    strcat(complete, kt->last);
    regfree(&kt->ctypes);
    regcomp(&kt->ctypes, complete, REG_EXTENDED);
    free(complete);
}

void add_type(int g, regmatch_t *re_groups, char *buffer, known_types *kt, Statistics *statistics_data, int line_num, char *filename) {
    char *new_types;
    char var_name[re_groups[g].rm_eo - re_groups[g].rm_so + 1];
    
    strncpy(var_name, buffer + re_groups[g].rm_so, re_groups[g].rm_eo - re_groups[g].rm_so);
    var_name[re_groups[g].rm_eo - re_groups[g].rm_so] = 0;
    new_types = malloc(strlen(kt->types) + 1 + strlen(var_name) + 1);
    new_types[0] = 0;
    strcat(new_types, kt->types);
    strcat(new_types, "|");
    strcat(new_types, var_name);
    update_types(kt, new_types);
    if (var_valid(new_types, statistics_data) != V_OK) {
        // se non è valida aggiunge l'errore
        statistics_add(statistics_data, line_num, filename);
    }
    // free(new_types);
    return;
}

// Aggiunge a kt gli eventuali typedef torvati e ricompila kt
void eventually_add_type(known_types *kt, char *buffer, Statistics *statistics_data, int line_num, char *filename) {
    size_t max_num_regex_groups = 10;
    regmatch_t re_groups[max_num_regex_groups];
    int is_typedef = 0;
    int is_struct = 0;
    int row_type = 0;

    if (!regexec(&kt->typedef_re, buffer, max_num_regex_groups, re_groups, 0)){
        is_typedef = V_IS_TYPEDEF;
    }
    if (!regexec(&kt->struct_re, buffer, max_num_regex_groups, re_groups, 0)){
        is_struct = V_IS_STRUCT;
    }

    row_type = is_typedef + is_struct;

    switch (row_type) {
    case 1:
        if (regexec(&kt->typedef_re, buffer, max_num_regex_groups, re_groups, 0) != 0) {
            return;
        }
        add_type(4, re_groups, buffer, kt, statistics_data, line_num, filename);
        break;
    case 2:
        if (regexec(&kt->struct_re, buffer, max_num_regex_groups, re_groups, 0) != 0) {
            return;
        }
        add_type(2, re_groups, buffer, kt, statistics_data, line_num, filename);
        break;
    case 3:
        if (regexec(&kt->typedef_struct_re, buffer, max_num_regex_groups, re_groups, 0) != 0) {
            return;
        }
        add_type(4, re_groups, buffer, kt, statistics_data, line_num, filename);
        // contare tra .rm_eo del gruppo 3 e .rm_eo del gruppo 4 quanti \n ci sono
        add_type(3, re_groups, buffer, kt, statistics_data, line_num, filename);
        break;
    default:
        return;
        break;
    }

    // TODO
    // se contiene typedef ma non struct usa C
    // se contiene struct usa A (se contiene anche typedef) o B 
    //     A: gruppo 3 e 4: 3 e 4 vanno aggiunti ai types e controllati
    //     char * regexString = "^[ \\t]*(typedef)*\\s*(struct)\\s*\\**\\s+(.*[^\\ ])\\s*\\{[^}]*\\}\\s*(.*[^\\ ])\\s*;";
    //     B: gruppo 2: 2 va controllato
    //     char * regexString = "^[ \\t]*(struct)\\s*\\**\\s+(.*[^\\ ])\\s*\\{[^}]*\\}\\s*;";
    // C: gruppo 4 va aggiunto a types e controllato    
    
        
}
