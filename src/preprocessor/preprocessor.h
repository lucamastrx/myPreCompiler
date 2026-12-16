#include <regex.h>
#include <libgen.h>		// dirname(fileName) -> la directory del file 

#ifndef INCLUDE_FUNC_H
#define INCLUDE_FUNC_H

#include "../declarations/declaration_checker.h"
#include "../statistics/statistics.h"
#include "../comments/comment_remover.h"
#include "../utils/utils.h"

#define INCLUDE_RE "^#include[ ]+[\"<]([^\">]+)[\">]"
//"^#include\s"([^"]+)""
#ifndef PATH_MAX
#define PATH_MAX 4096
#endif


/** @brief Effettua il pasrsing del file `filename` controllando le variabili 
 *  @param filename è il nome del file da controllare
 *  @param fdout è il file descriptor del file di output
 *  @param statistics_data è la struttura dati che conterrà le statistiche sui file esaminati
 *
 *  @return 1 se ci sono errori, 0 altrimenti.
 */
int include_func(char *filename, FILE *fdout, Statistics *statistics_data);

#endif
