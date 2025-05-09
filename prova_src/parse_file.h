#include <regex.h>

#ifndef PARSE_FILE_H
#define PARSE_FILE_H

#include "check_var.h"
#include "statistics.h"

/*  @brief Effettua il pasrsing del file `filename` controllando le variabili 
 *  @param filename è il nome del file da controllare
 *  @param fdout è il file descriptor del file di output
 *  @param statistics_data è la struttura dati che conterrà le statistiche sui file esaminati
 */
void parse_file(char *filename, FILE *fdout, statistics *statistics_data);

#endif