#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>	
#include <unistd.h>   // ftruncate, fileno
#include <sys/stat.h> 

#define BUFFER_SIZE 1024
#define MAX_COPIE 100
#define MAX_LUNGHEZZA 256

#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define BOLD    "\x1b[1m"
#define RESET   "\x1b[0m"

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

#endif
