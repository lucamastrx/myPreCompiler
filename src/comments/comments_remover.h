#ifndef COMMENTS_REMOVER_H
#define COMMENTS_REMOVER_H

#include <stdio.h>
#include "..\statistics\stat.h"

/**
 * Rimuove i commenti da un file C aperto in modalità lettura-scrittura.
 * 
 * @param input Puntatore al file da elaborare.
 * @param stat Puntatore alla struttura in cui salvare le statistiche dell'elaborazione.
 * @return 0 se l'operazione ha successo, -1 se il puntatore al file è NULL.
 */
int remove_comments(FILE *input, Statistiche *stat);

#endif
