#ifndef COMMENTS_REMOVER_H
#define COMMENTS_REMOVER_H

#include "../statistics/statistics.h"


/**
 * Rimuove i commenti da una riga di codice C, modificando la riga in-place.
 * Sostituisce i caratteri dei commenti con spazi e aggiorna le statistiche.
 * 
 * @param line Riga di codice da elaborare.
 * @param length Lunghezza della riga.
 * @param stats Puntatore alla struttura statistica (può essere NULL).
 * @param in_multiline_comment Stato: 1 se si è dentro un commento blocco.
 * @param in_string Stato: 1 se si è dentro una stringa.
 * 
 * @return 0 in caso di successo.
 */
int comments_remover(char *line, int length, Statistics *stats, int *in_multiline_comment, int *in_string);


#endif // COMMENTS_REMOVER_H