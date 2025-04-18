#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <stdbool.h>

/**
 * @brief Verifica se il file esiste e se è accessibile secondo i parametri.
 *
 * Effettua controlli su:
 *  - presenza del file
 *  - permessi di lettura/scrittura
 *  - opzionalmente se il file è non vuoto
 *
 * @param filename Nome del file da controllare.
 * @param require_read Se true, il file deve essere leggibile.
 * @param require_write Se true, il file deve essere scrivibile.
 * @param require_nonempty Se true, il file non deve essere vuoto.
 * @return true se tutti i controlli passano, false altrimenti.
 */
bool validate_file(const char *filename, bool require_read, bool require_write, bool require_nonempty);

#endif
