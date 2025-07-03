#include "check_var.h"

/* pulisce una eventuale variabile dagli spazi e * iniziali 
 * ed eliminando il resto dopo un eventuale segno di =
 * resstituisce la variabile pulita*/
char * clean_var(char * var_name) {
    char *new_var_name; 
    new_var_name = var_name;
    int realstart = 0;
    for (size_t i = 0; i < strlen(new_var_name); i++) {
        if ((new_var_name[i] != ' ') && (new_var_name[i] != '*')) {
            realstart = i;
            break;
        }
    }
    new_var_name = new_var_name + realstart;
    for (size_t i = 0; i < strlen(new_var_name); i++) {
        if (new_var_name[i] == '='){
            new_var_name[i] = '\0';
            break;
        }
    }
    return new_var_name;
}

/* riceve in input la variabile e 
 * controlla se la stringa passata è una variabile valida
 * cioè se rispetta le regole: 
 * 1. parola unica
 * 2. può contenere solo lettere, numeri, underscore
 * 3. non è un keyword C
 * 4. la prima lettera non è un numero
 * se si ritorna V_OK
 * altrimenti V_ERROR_...*/
int var_valid(char *var_name, Statistics *statistics_data, int add_error) {
    static int compiled = 0;
    static regex_t spaces;
    static regex_t word;
    static regex_t keyword;
    static regex_t notWord;
    size_t max_num_regex_groups = 10; // massimo numero di gruppi nelle re
    regmatch_t re_groups[max_num_regex_groups]; // contiene i matched groups
    //se non sono state ancora compilate, compila le necessarie regular expression
    if (compiled == 0) {
        compiled = 1;
        regcomp(&spaces, "\\s+", REG_EXTENDED);
        regcomp(&word, "^\\w+$", REG_EXTENDED);
        regcomp(&keyword, C_KEYWORDS, REG_EXTENDED);
        regcomp(&notWord, "\\W", REG_EXTENDED);
    }

    char *new_var_name = SAFEMALLOC(strlen(var_name) + 1);
    char *xnew_var_name = new_var_name;
    strcpy(new_var_name, var_name);
    int realstart = 0;
    for (size_t i = 0; i < strlen(new_var_name); i++) {
        if ((new_var_name[i] != ' ') && (new_var_name[i] != '*')) {
            realstart = i;
            break;
        }
    }
    new_var_name = new_var_name + realstart;
    for (size_t i = 0; i < strlen(new_var_name); i++) {
        if (new_var_name[i] == '='){
            new_var_name[i] = '\0';
            break;
        }
    }

    // stiamo esaminando una nuova variabile, quindi viene aggiunta alla statistica
    if (add_error == 0) {
        statistics_data->totals++;
    }
    
    // se contiene spazi
    if (!regexec(&spaces, new_var_name, max_num_regex_groups, re_groups, 0)) {
        if (add_error == 0) {
            statistics_data->total_errors++;
        }
        free(xnew_var_name);
        return V_ERROR_SPACE;
    }

    // sex contiene caratteri non validi
    if (regexec(&word, new_var_name, max_num_regex_groups, re_groups, 0)) {
        if (add_error == 0) {
            statistics_data->total_errors++;
        }
        free(xnew_var_name);
        return V_ERROR_NOTALNUM;
    }

    // se è una keyword
    if (!regexec(&keyword, new_var_name, max_num_regex_groups, re_groups, 0)) {
        if (add_error == 0) {
            statistics_data->total_errors++;
        }
        free(xnew_var_name);
        return V_ERROR_KEYWORD_USED;
    }

    // se il primo carattere è un numero
    if (isdigit(new_var_name[0])){
        if (add_error == 0) {
            statistics_data->total_errors++;
        }
        free(xnew_var_name);
        return V_ERROR_START_WITH_DIGIT;
    }

    if (!regexec(&notWord, new_var_name, max_num_regex_groups, re_groups, 0)) {
        if (add_error == 0) {
            statistics_data->total_errors++;
        }
        free(xnew_var_name);
        return V_ERROR_NOTALNUM;
    }
    // se ad_error
    free(xnew_var_name);
    return V_OK;

}

/* Prende in input una riga di codice e cerca al suo interno una variabile
 * se la trova la passa a var_valid 
 */
void find_var(known_types *kt, char *line, int line_lenght, Statistics *statistics_data, char *filename, int line_num, int add_error) {
    int end_with_a_semicolon;
    size_t max_num_regex_groups = 10;
    regmatch_t re_groups[max_num_regex_groups];
    regmatch_t re_groups2[max_num_regex_groups];
    
    // Alloca un buffer temporaneo null-terminato
    // e ci copia dentro la linea da esaminare
    char *line_copy = SAFEMALLOC(line_lenght + 1);
    
    strncpy(line_copy, line, line_lenght);
    line_copy[line_lenght] = '\0';  // Termina la stringa

    // crea due variabili che serviranno per le copie della riga per l'uso successivo di `strtok` 
    char *source;
    char *rsource = SAFEMALLOC(strlen(line_copy) + 1);
    
    char *tsource = SAFEMALLOC(strlen(line_copy) + 1);
    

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

                        if (!regexec(&kt->has_comma_re, var_name, max_num_regex_groups, re_groups2, 0)) {
                            // split e richiama se stessa
                            char *source;
                            char *rsource = SAFEMALLOC(strlen(var_name) + 1);
                            strcpy(rsource, var_name+re_groups[g].rm_so);
                            // char *rsource = SAFEMALLOC(strlen(var_name) + 1);
                            // int result = V_OK;
                            source = strtok(rsource, ",");
                            while (source != NULL) {
                                if (var_valid(source, statistics_data, add_error) != V_OK) {
                                    errors_add(statistics_data, line_num, filename, clean_var(source));
                                }
                                source = strtok(NULL, ","); 
                            }
                            return;
                        }

                        if (var_valid(var_name + re_groups[g].rm_so, statistics_data, add_error) != V_OK) {
                            // se non è valida aggiunge l'errore
                            errors_add(statistics_data, line_num, filename, clean_var(var_name + re_groups[g].rm_so));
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
        kt->first = SAFEMALLOC(strlen(FIRST_RE)+1);
        kt->last = SAFEMALLOC(strlen(SECOND_RE)+1);
        strcpy(kt->first, FIRST_RE);
        strcpy(kt->last, SECOND_RE);
        kt->types = SAFEMALLOC(1);
        strcpy(kt->types, "");
        complete = SAFEMALLOC(strlen(kt->first)+strlen(kt->last)+strlen(kt->types));
        complete[0] = 0;
        strcat(complete, kt->first);
        strcat(complete, kt->last);
        strcat(complete, kt->types);
        regcomp(&kt->semicolon, ";", REG_EXTENDED);
        regcomp(&kt->ctypes, complete, REG_EXTENDED);
        regcomp(&kt->typedef_re, TYPEDEF_RE, REG_EXTENDED);
        regcomp(&kt->typedef_struct_re, TYPEDEF_STRUCT_RE, REG_EXTENDED);
        regcomp(&kt->struct_re, STRUCT_RE, REG_EXTENDED);
        regcomp(&kt->has_struct_re, HAS_STRUCT_RE, REG_EXTENDED);
        regcomp(&kt->has_comma_re, HAS_COMMA_RE, REG_EXTENDED);
        regcomp(&kt->has_equal_re, HAS_EQUAL_RE, REG_EXTENDED);
        free(complete);
    }
}

// Ricompila le regular expression in base ai nuovi types
void update_types(known_types *kt, char *new_types) {
    char *complete;
    
    free(kt->types);

    kt->types = new_types;
    
    complete = SAFEMALLOC(strlen(kt->first)+strlen(kt->last)+strlen(kt->types));
    complete[0] = 0;
    strcat(complete, kt->first);
    strcat(complete, kt->types);
    strcat(complete, kt->last);
    regfree(&kt->ctypes);
    regcomp(&kt->ctypes, complete, REG_EXTENDED);
    free(complete);
}

// conta il numero di righe nel risultato di una regex
// utile per stabilire la giusta riga in un typedef struct multiriga
int count_lf(char*buffer, size_t stop){
    int num_lf = 0; 
    for (size_t i = 0; i < stop; i++) {
        if (buffer[i] == '\n') {
            num_lf += 1;
        }
    }
    return num_lf;    
}
void add_type(int g, regmatch_t *re_groups, char *buffer, known_types *kt, Statistics *statistics_data, int line_num, char *filename, int add_error) {
    char *new_types;
    char var_name[re_groups[g].rm_eo - re_groups[g].rm_so + 1];
    
    strncpy(var_name, buffer + re_groups[g].rm_so, re_groups[g].rm_eo - re_groups[g].rm_so);
    var_name[re_groups[g].rm_eo - re_groups[g].rm_so] = 0;
    new_types = SAFEMALLOC(strlen(kt->types) + 1 + strlen(var_name) + 1);
    new_types[0] = 0;
    strcat(new_types, kt->types);
    strcat(new_types, "|");
    strcat(new_types, var_name);
    if (var_valid(var_name, statistics_data, add_error) != V_OK) {
        // se non è valida aggiunge l'errore a meno che non sia solo un check
        if (add_error == 0) {
            errors_add(statistics_data, line_num + count_lf(buffer, re_groups[g].rm_eo), filename, clean_var(var_name));
        }
    } else {
        update_types(kt, new_types);
    }
    // free(new_types);
    return;
}

// Aggiunge a kt gli eventuali typedef torvati e ricompila kt
void eventually_add_type(known_types *kt, char *buffer, char *all_buffer, Statistics *statistics_data, int line_num, char *filename, int add_error) {
    size_t max_num_regex_groups = 10;
    regmatch_t re_groups[max_num_regex_groups];
    int is_typedef = 0;
    int is_struct = 0;
    int row_type = 0;
    add_error = 1;

    if (!regexec(&kt->typedef_re, all_buffer, max_num_regex_groups, re_groups, 0)){
        is_typedef = V_IS_TYPEDEF;
    }
    if (!regexec(&kt->has_struct_re, all_buffer, max_num_regex_groups, re_groups, 0)){
        is_struct = V_IS_STRUCT;
    }
    

    row_type = is_typedef + is_struct;

    switch (row_type) {
    case 1:
        if (regexec(&kt->typedef_re, buffer, max_num_regex_groups, re_groups, 0) != 0) {
            return;
        }
        add_type(1, re_groups, buffer, kt, statistics_data, line_num, filename, add_error);
        break;
    case 2:
        if (regexec(&kt->struct_re, buffer, max_num_regex_groups, re_groups, 0) != 0) {
            return;
        }
        add_type(2, re_groups, buffer, kt, statistics_data, line_num, filename, add_error);
        break;
    case 3:
        if (regexec(&kt->typedef_struct_re, all_buffer, max_num_regex_groups, re_groups, 0) != 0) {
            return;
        }
        add_type(4, re_groups, all_buffer, kt, statistics_data, line_num, filename, 0);
        // contare tra .rm_eo del gruppo 3 e .rm_eo del gruppo 4 quanti \n ci sono
        add_type(3, re_groups, all_buffer, kt, statistics_data, line_num, filename, 0);
        break;
    default:
        return;
        break;
    }    
        
}
