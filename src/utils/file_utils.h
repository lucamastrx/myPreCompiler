#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <stdbool.h>
#include <string.h>
#include <stdio.h>

#define BUFFER_SIZE 1024

#define MAX_COPIE 100
#define MAX_LUNGHEZZA 256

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
 * @brief Copia il contenuto di un file originale in un nuovo file e chiude il file originale.
 * 
 * Questa funzione utilizza la funzione `copy_file_from_fp` per copiare il contenuto del file `originale`
 * in un nuovo file di destinazione con il nome specificato da `nomeCopia`. Dopo aver completato la copia,
 * la funzione chiude il file `originale` e riapre il file copiato con la modalità specificata in `modalitaCopia`.
 * 
 * @param originale Puntatore al file di origine da copiare. Deve essere già aperto in modalità lettura binaria (`rb`).
 * @param nomeCopia Il nome del file di destinazione dove verrà copiato il contenuto del file originale.
 * @param modalitaCopia La modalità con cui aprire il file di destinazione dopo la copia. Ad esempio, "r", "w", "a" ecc.
 * 
 * @return FILE* Puntatore al file di destinazione riaperto con la modalità specificata. 
 *         Se si verifica un errore in una delle fasi, viene restituito `NULL`.
 * 
 * @note Se la funzione `copy_file_from_fp` fallisce (ad esempio, se il file originale non è leggibile o se non è possibile creare il file di destinazione),
 *       la funzione restituirà `NULL` e chiude comunque il file originale.
 * 
 * @see copy_file_from_fp()
 */
FILE* copy_file_from_fp_and_close_original(FILE *originale, const char *nomeCopia, const char *modalitaCopia) {

/**
 * @brief Crea una copia di un file a partire da un FILE* già aperto.
 *
 * @note IMPORTANTE: IL FILE IN INPUT DEVE ESSERE APERTO IN MODALITA' "rb"
 *
 * La funzione legge il contenuto del file puntato da `originale` (che
 * deve essere aperto in lettura "rb") e crea una nuova copia
 * con nome `nomeCopia`. (Se il file già esiste viene sovrascritto)
 * Il file copia viene poi riaperto con `modalitaCopia`
 * e restituito.
 *
 * @param originale Puntatore FILE* al file da copiare (già aperto).
 * @param nomeCopia Nome da dare al nuovo file copia (es: "output.bin").
 * @param modalitaCopia Modalità di apertura della copia (es: "r+", "a+", ecc.).
 * @return FILE* Puntatore alla copia del file, aperta nella modalità richiesta.
 *         Restituisce NULL in caso di errore.
 */
FILE* copy_file_from_fp(FILE *originale, const char *nomeCopia, const char *modalitaCopia);

/**
 * @brief Verifica che un file già aperto sia correttamente leggibile, scrivibile o flushabile.
 *
 * Questa funzione esegue controlli sui seguenti aspetti:
 *   - Lettura: legge un byte dal file e lo rimette (se EOF o errore, fallisce).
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

#endif
