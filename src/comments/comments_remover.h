#ifndef COMMENTS_REMOVER_H
#define COMMENTS_REMOVER_H

#include <stdio.h>
#include "../statistics/statistics.h"


/**
 * @brief Rimuove i commenti da un file sorgente C e ne salva il contenuto "pulito" in un buffer.
 *
 * Questa funzione legge un file C e rimuove tutti i commenti sia in stile C (`/* ... * /`) 
 * che in stile C++ (`// ...`). I commenti vengono sostituiti da spazi, mantenendo intatta 
 * la struttura del file. Le stringhe e i caratteri letterali vengono gestiti correttamente.
 *
 * @param input Puntatore al file di input aperto in modalità lettura.
 * @param buffer Puntatore al buffer dove verrà scritto il contenuto senza commenti.
 * @param stat Puntatore alla struttura `Statistics` per aggiornare il numero di righe eliminate.
 *
 * @return 0 in caso di successo, -1 in caso di errore (input o buffer null).
 */
int remove_comments(FILE *input, char *buffer, Statistics *stat);

#endif // COMMENTS_REMOVER_H

