#include "test3.h" // dovrebbe attivare il ramo di inclusione
//#include "non_esiste.h"  // togliere il commento per testare l'errore di inclusione
#include "test3_1.h"
// Commento su una sola riga

/*
   Commento multilinea
   che non deve interferire
   con il parsing
*/

// Dichiarazioni corrette
int variabileValida;
float _altroValido123;

// Dichiarazioni errate
int 1variabileInvalida;
char con spazio;      // contiene spazio
int if;               // "if" è una keyword
double double;        // doppio errore: keyword + ridichiarazione
int con_spazio ;      // anche questo potrebbe essere rilevato (spazio interno)

Studente st;


/* Stringa che contiene simboli simili a commenti */
char *test;

// Riga senza newline alla fine
int ultimaVariabile;

int main(int argc, char const *argv[])
{
    printf("Stringa con // finto commento\n"); 
    printf("Stringa con /* finto commento */ dentro\n");
    printf("Stringa con #include \"finto.h\"\n");

    st.id = con_spazio;
    return 0;
}
