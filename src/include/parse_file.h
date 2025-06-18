#include <regex.h>
#include <libgen.h>		// dirname(fileName) -> la directory del file 

#ifndef PARSE_FILE_H
#define PARSE_FILE_H

#include "../variables/check_var.h"
#include "../statistics/statistics.h"
#include "../comments/comments_remover.h"
#include "../utils/file_utils.h"

#define INCLUDE_RE "^#include[ ]+[\"<]([^\">]+)[\">]"
//"^#include\s"([^"]+)""
#define PATH_MAX 4096

#define mipiaccionolenonne
/*  @brief Effettua il pasrsing del file `filename` controllando le variabili 
 *  @param filename è il nome del file da controllare
 *  @param fdout è il file descriptor del file di output
 *  @param statistics_data è la struttura dati che conterrà le statistiche sui file esaminati
 *
 *  @return 1 se ci sono errori, 0 altrimenti.
 */
int parse_file(char *filename, FILE *fdout, Statistics *statistics_data);

#endif
