# Descrizione del programma di esempio
Compilare il programma eseguendo nella directory `prova_src` il comando: `make prova`.
Il programma per essere eseguito richiede un argomento:
    `./prova 0` per effettuare l'output su stdout
    `./prova 1` per effettuare l'output su stderr
    `./prova 2` per effettuare l'output su file di output per ora chiamato `output_test1.c`

Il programma prevede che i file di test siano, rispetto al programma, in:
    `../test/test1/test1.c` e `../test/test1/test1.h`

Il programma effetua una simulazione di un include includendo test1.h direttamente.

Attualmente l'output, per motivi di debug, prevede la stampa del numero di riga e la riga viene circondata da `'`.

# TODO
- Terminare in check_var il parsing delle struct multilinea, anche in presenza di eventuali typedef
    ```
    typedef struct _a{
        int b;
        int c;
    } a;
    ```
    e
    ```
    struct a {
        int b;
        int c;
    };
    ```
- Aggungere il getopt in main
- Aggiungere la funzione per l'eleliminazione dei commenti
- Aggiungere la funzione per gli include