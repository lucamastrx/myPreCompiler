#include "file_utils.h"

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



int get_line_count(const char* filename) {
    FILE *fd = fopen(filename, "r");
    if (!fd) {
        return -1;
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

