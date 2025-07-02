#include "file_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>   // strerror
#include <errno.h>	
#include <stdbool.h>
#include <unistd.h>   // ftruncate, fileno  


void* safe_malloc(size_t n, unsigned long line) {
    void* m = malloc(n);
    if (!m)
    {
        fprintf(stderr, "[%s:%lu]Out of memory(%lu bytes)\n",
                __FILE__, line, (unsigned long)n);
        exit(EXIT_FAILURE);
    }
    return m;
}

size_t get_file_dim(FILE* file) {
    if (!file) {
        return (size_t)-1;
    }

    long posizione_corrente = ftell(file);  // Salva la posizione attuale
    if (posizione_corrente == -1L) {
        return (size_t)-1;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        return (size_t)-1;
    }

    long fine = ftell(file);
    if (fine == -1L) {
        return (size_t)-1;
    }

    // Ripristina posizione originale
    fseek(file, posizione_corrente, SEEK_SET);

    return (size_t)fine;
}

int get_line_count(const char* filename) {
    FILE *fd = fopen(filename, "r");
    if (!fd) {
        return 1;
    }
    /* if (validate_opened_file(fd, true, false, false, false) == NULL) {
        return -1;
    } */
    
    int righe = 0;
    int ch;
    if ((ch = fgetc(fd)) == EOF) {
        return 0;
    }
    while ((ch = fgetc(fd)) != EOF) {
        if (ch == '\n') {
            // righe++;
            int ch2 = fgetc(fd);
            if (ch2 !=  EOF) {
                righe++;
            } else {break;}
            fseek(fd, -1, SEEK_CUR);
        }
    }
    righe++;
    /* // Se il file non è vuoto e non termina con \n, conta anche l’ultima riga
    if (ftell(fd) > 0 && ch != '\n') {
        righe++;
    } */

    fclose(fd);
    return righe;
}

FILE* copy_file_from_fp_and_close_original(FILE *originale, const char *nomeCopia, const char *modalitaCopia) {
    // Usa la funzione esistente per copiare il file
    FILE *fileCopia = copy_file_from_fp(originale, nomeCopia, modalitaCopia);
    if (!fileCopia) {
    	fclose(originale);
        return NULL;  // Se la copia fallisce, ritorna NULL
    }

    // Dopo la copia, chiudi il file originale
    fclose(originale);

    // Restituisci il file della copia aperto con la modalità desiderata
    return fileCopia;
}

FILE* copy_file_from_fp(FILE *originale, const char *nomeCopia, const char *modalitaCopia) {
    if (!originale || !nomeCopia || !modalitaCopia) {
        fprintf(stderr, "Parametri non validi.\n");
        return NULL;
    }
    
    // Verifica che il file sia leggibile (tipo aperto in "rb")
    char testByte;
    if (fread(&testByte, 1, 1, originale) != 1 && ferror(originale)) {
        fprintf(stderr, "Errore: il file originale non è leggibile. Forse non è aperto in 'rb'?\n");
        //clearerr(originale); // reset errori per sicurezza
        return NULL;
    }

    // Vai all'inizio del file da copiare
    fseek(originale, 0, SEEK_SET);

    // Apri il file di destinazione in scrittura binaria
    FILE *destFile = fopen(nomeCopia, "wb");
    if (!destFile) {
        perror("Errore creazione file copia");
        return NULL;
    }

    // Copia contenuto
    char buffer[BUFFER_SIZE];
    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, originale)) > 0) {
        fwrite(buffer, 1, bytesRead, destFile);
    }

    fclose(destFile);

    // Riapri la copia con la modalità specificata
    FILE *fileCopia = fopen(nomeCopia, modalitaCopia);
    if (!fileCopia) {
        perror("Errore apertura file copia");
        return NULL;
    }

    return fileCopia;
}

FILE *validate_opened_file(FILE *file, bool test_read, bool test_write, bool test_flush, bool check_nonempty) {
    if (file == NULL) {
        fprintf(stderr, "Errore: file NULL fornito a validate_opened_file\n");
        return NULL;
    }

    // Controllo se il file è vuoto (solo se richiesto)
    if (check_nonempty) {
        long pos = ftell(file);
        if (pos == -1L) {
            perror("Errore nel salvataggio della posizione file");
            fclose(file);
            return NULL;
        }

        // Leggi il primo byte per verificare se il file è vuoto
        int c = fgetc(file);
        if (c == EOF) {
            if (ferror(file)) {
                perror("Errore durante la lettura del file (file corrotto)");
            } else {
                fprintf(stderr, "Errore: il file è vuoto\n");
            }
            fclose(file);
            return NULL;
        }

        // Ripristina la posizione del file
        if (fseek(file, pos, SEEK_SET) != 0) {
            perror("Errore nel ripristino della posizione del file");
            fclose(file);
            return NULL;
        }
    }

    // Test di lettura: legge un byte e lo rimette (se possibile)
    if (test_read) {
        int c = fgetc(file);
        if (c == EOF) {
            if (ferror(file)) {
                perror("Errore durante la lettura del file");
            } else if (feof(file)) {
                fprintf(stderr, "Attenzione: file vuoto o EOF\n");
            }
            fclose(file);
            return NULL;
        } else {
            ungetc(c, file);  // Rimette il byte nel buffer
        }
    }

    // Test di scrittura: scrive un byte, poi annulla la modifica
    if (test_write) {
        long pos = ftell(file);
        if (pos == -1L) {
            perror("Errore nel salvataggio della posizione file");
            fclose(file);
            return NULL;
        }

        if (fputc(0, file) == EOF) {
            perror("Errore durante la scrittura di test");
            fclose(file);
            return NULL;
        }

        if (fflush(file) == EOF) {
            perror("Errore durante il flush dopo la scrittura");
            fclose(file);
            return NULL;
        }

        if (ftruncate(fileno(file), pos) != 0) {
            perror("Errore durante il ripristino del file dopo scrittura di test");
            fclose(file);
            return NULL;
        }

        if (fseek(file, pos, SEEK_SET) != 0) {
            perror("Errore nel riposizionamento dopo la scrittura di test");
            fclose(file);
            return NULL;
        }
    }

    // Flush finale se richiesto
    if (test_flush) {
        if (fflush(file) == EOF) {
            perror("Errore durante il flush del file");
            fclose(file);
            return NULL;
        }
    }

    return file; // tutto ok
}

// Restituisce una nuova stringa con "_copy", da un buffer interno statico
const char* aggiungi_copy(const char* nome) {
    static char buffer[MAX_COPIE][MAX_LUNGHEZZA];
    static int indice = 0;

    const char* suffisso = "_copy";

    // Calcola posizione del buffer da usare (ciclicamente)
    int posizione = indice % MAX_COPIE;
    indice++;

    // Controlla che ci stia tutto
    if (strlen(nome) + strlen(suffisso) + 1 > MAX_LUNGHEZZA) {
        return NULL;
    }

    strcpy(buffer[posizione], nome);
    strcat(buffer[posizione], suffisso);

    return buffer[posizione];
}

// Restituisce una nuova stringa senza "_copy", da un buffer interno statico
const char* rimuovi_copy(const char* nome_con_copy) {
    static char buffer[MAX_COPIE][MAX_LUNGHEZZA];
    static int indice = 0;

    const char* suffisso = "_copy";
    size_t len = strlen(nome_con_copy);
    size_t suff_len = strlen(suffisso);

    int posizione = indice % MAX_COPIE;
    indice++;

    if (len >= suff_len && strcmp(nome_con_copy + len - suff_len, suffisso) == 0) {
        // Rimuove "_copy"
        if (len - suff_len >= MAX_LUNGHEZZA) {
            return NULL;
        }
        strncpy(buffer[posizione], nome_con_copy, len - suff_len);
        buffer[posizione][len - suff_len] = '\0';
    } else {
        // Copia intera stringa
        if (len + 1 > MAX_LUNGHEZZA) {
            return NULL;
        }
        strcpy(buffer[posizione], nome_con_copy);
    }

    return buffer[posizione];
}

// ------------------------------------------------------------------------------------------------------------- //
/*
static bool file_exists(const char *filename) {
    if (filename == NULL || filename[0] == '\0') {
        fprintf(stderr, "Errore: nome file non valido\n");
        return false;
    }

    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Errore apertura file (verifica esistenza)");
        return false;
    }

    fclose(file);
    return true;
}

static bool file_is_nonempty(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Errore apertura file per verifica non-vuoto");
        return false;
    }

    int c = fgetc(file);
    fclose(file);
    return c != EOF;
}

static bool file_is_writable(const char *filename) {
    FILE *file = fopen(filename, "a");
    if (!file) {
        perror("Errore apertura file per scrittura");
        return false;
    }

    if (fputc('\0', file) == EOF) {
        perror("Errore scrittura su file");
        fclose(file);
        return false;
    }

    // Non lasciamo il file modificato
    fflush(file);
    fseek(file, -1, SEEK_END);
    ftruncate(fileno(file), ftell(file));

    fclose(file);
    return true;
}

bool validate_file(const char *filename, bool require_read, bool require_write, bool require_nonempty) {
    if (!file_exists(filename)) return false;

    if (require_read) {
        FILE *file = fopen(filename, "r");
        if (!file) {
            perror("Errore apertura file per lettura");
            return false;
        }
        fclose(file);
    }

    if (require_write) {
        if (!file_is_writable(filename)) return false;
    }

    if (require_nonempty) {
        if (!file_is_nonempty(filename)) {
            fprintf(stderr, "Errore: file vuoto\n");
            return false;
        }
    }

    return true;
}
*/
