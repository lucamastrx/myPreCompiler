#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <stdbool.h>
#include <string.h>
#include <stdio.h>

#define BUFFER_SIZE 1024

#define MAX_COPIE 100
#define MAX_LUNGHEZZA 256

/**
 * @brief funzione per avere sempre una malloc sicura, in caso di errore esce con `EXIT_FAILURE`
 * e stmpa su stderr la riga che causa errore e quanto deve allocare `n`
 * @param n dimensione da allocare
 * @param line 
 * @return il puntatore alla zona di memoria allocata
 */
void* safe_malloc(size_t n, unsigned long line);
#define SAFEMALLOC(n) safe_malloc(n, __LINE__)

/**
 * @brief Restituisce il numero di righe in un file già aperto.
 *
 * @param file Puntatore a FILE già aperto (in lettura).
 * @return Numero di righe trovate, oppure (size_t)-1 in caso di errore.
 *
 * @note La posizione del file viene ripristinata al termine.
 */
int get_line_count(const char* filename);


/**
 * @brief Verifica che un file già aperto sia correttamente leggibile, scrivibile o flushabile.
 *
 * Questa funzione esegue controlli sui seguenti aspetti:
 *   - Lettura: legge un byte dal file (se EOF o errore, fallisce).
 *   - Scrittura: scrive un byte temporaneo, poi lo rimuove (con ftruncate).
 *   - Flush: forza il flush del buffer associato al file per assicurarsi che non ci siano errori.
 * 	 - Contenuto: controlla se la posizione dell'ultimo carattere.
 *
 * @param file FILE* già aperto (non deve essere NULL)
 * @param test_read Se true, controlla che sia possibile leggere dal file.
 * @param test_write Se true, verifica la possibilità di scrivere e poi annulla la modifica.
 * @param test_flush Se true, forza un fflush e controlla eventuali errori.
 * @param check_nonempty Se true, controlla che il file non sia vuoto.
 *
 * @return Il puntatore FILE* originale se tutti i test passano; NULL in caso di errore (messaggi su stderr).
 *
 * @example
 *	FILE *f = fopen("test.txt", "rb+");
 *	FILE *validated = validate_opened_file(f, true, true, false);
 *	if (!validated) {
 *		// Gestisci errore (es: ritorna o esci)
 *		return 1;
 *	}
 *
 *	// Usa `validated` normalmente
 */
FILE *validate_opened_file(FILE *file, bool test_read, bool test_write, bool test_flush, bool check_nonempty);

/**
 * @brief Restituisce una nuova stringa ottenuta aggiungendo "_copy" alla fine della stringa originale.
 *
 * La funzione utilizza un insieme di buffer statici interni per evitare l'uso di allocazione dinamica.
 * Ogni chiamata alla funzione restituisce un puntatore a una stringa memorizzata in un buffer interno,
 * che verrà riutilizzato ciclicamente dopo MAX_COPIE chiamate.
 *
 * @param nome La stringa di partenza a cui aggiungere il suffisso "_copy".
 *
 * @return Puntatore a una stringa statica contenente il risultato, oppure NULL se la lunghezza totale
 *         supera MAX_LUNGHEZZA caratteri.
 *
 * @note Non è necessario (né possibile) liberare la memoria restituita.
 *       Tuttavia, il contenuto sarà sovrascritto dopo MAX_COPIE chiamate alla funzione.
 *       Se si desidera conservare il risultato, copiarlo in un buffer proprio.
 *
 * @example
 *     const char* copia = aggiungi_copy("file.txt");
 *     printf("%s\n", copia); // Output: file.txt_copy
 */
const char* aggiungi_copy(const char* nome);

/**
 * @brief Restituisce una nuova stringa con il suffisso "_copy" rimosso, se presente.
 *
 * Utilizza un set di buffer statici ciclici per evitare allocazione dinamica.
 * Ogni chiamata restituisce un puntatore a un buffer interno che verrà riutilizzato dopo MAX_COPIE chiamate.
 *
 * @param nome_con_copy La stringa da elaborare.
 * @return Puntatore a una stringa senza "_copy", oppure NULL se la lunghezza è eccessiva.
 *
 * @note Il risultato va copiato se deve essere conservato a lungo.
 */
const char* rimuovi_copy(const char* nome_con_copy);

#endif
