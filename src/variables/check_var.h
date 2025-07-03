#ifndef CHECK_VAR_H
#define CHECK_VAR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>
#include <errno.h>
#include <ctype.h>
#include <sys/stat.h>
#include "../statistics/statistics.h"
#include "../utils/file_utils.h"

#define FIRST_RE "\\s*(((typedef|register|volatile|void|_Bool|complex|_Complex|auto|const|static|struct|unsigned|long|short|int|float|char|double|\\w+_t"
#define SECOND_RE ")*)*[ *])*([^;[()]*[^ ();[])"
#define TYPEDEF_RE "^[ \\t]*typedef\\s+\\w+\\s+\\**(.+);"
#define TYPEDEF_STRUCT_RE "^[ \\t]*(typedef)*\\s*(struct)\\s*\\**\\s*([^{}]*[^\\ ])\\s*\\{[^}]*\\}\\s*([^{};]*[^\\ ])\\s*;"
#define STRUCT_RE "^[ \\t]*(struct)\\s*\\**\\s+(.*[^\\ ])\\s*\\{[^}]*\\}\\s*;"
#define HAS_STRUCT_RE "[^;]*(struct)"
#define HAS_COMMA_RE ","
#define HAS_EQUAL_RE "="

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

#define V_OK 0
#define V_ERROR_SPACE -1
#define V_ERROR_NOTALNUM -2
#define V_ERROR_KEYWORD_USED -3
#define V_ERROR_START_WITH_DIGIT -4
#define V_NO_ADD -5

#define V_IS_TYPEDEF 1
#define V_IS_STRUCT 2

/** 
 *  @brief struttura contenente tutte le regular expression utilizzate 
 *   per riconoscere le dichiarazioni di variabili
 */
typedef struct _known_types {
    char *first;                // prima parte della re per riconoscere i tipi
    char *types;                // tipi dinamicamente raccolti dai file
    char *last;                 // seconda parte della re per riconoscere i tipi
    regex_t ctypes;             // re compilata a partire da first, types, last
    regex_t semicolon;          // re per riconoscere il ;
    regex_t typedef_re;         // re per riconoscere typedef
    regex_t typedef_struct_re;  // re per riconoscere typedef più struct
    regex_t struct_re;          // re per riconoscere struct
    regex_t has_struct_re;      // re per riconoscere struct composte anche in typedef
    regex_t has_comma_re;          // re per riconoscere presenza ,
    regex_t has_equal_re;          // re per riconoscere presenza =
} known_types;

/**  
 *  @brief Prende in input una riga di codice e cerca al suo interno una variabile
 *  @param kt contiene la struttura `known_types`
 *  @param line è la riga che stiamo esaminando
 *  @param line_lenght è la lunghezza della riga
 *  @param statistics_data è la struttura che conterrà le statistiche su quanto esaminato
 *  @param filename è il nome del file in esame
 *  @param line_num è il numero di riga in esame
 */
void find_var(known_types *kt, char *line, int line_lenght, Statistics *statistics_data, char *filename, int line_num, int add_error);


/**
 *  @brief Compila tutte le regular expression utilizzate in `find_var`
 *  @param kt è la struttura `known_types`
 */
void compile_types(known_types *kt);


/** 
 *  @brief Aggiunge a `kt` gli eventuali typedef torvati e ricompila `kt`
 *  @param kt è la struttura `known_types` 
 *  @param buffer è la parte di testo da esaminare
 */
void eventually_add_type(known_types *kt, char *buffer, char *all_buffer, Statistics *statistics_data, int line_num, char *filename, int add_error);


#endif
