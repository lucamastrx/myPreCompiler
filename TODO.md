# TODO
| Status     | Task     							     | Note  											|
| :--------: | ----------------------------------------- | ------------------------------------------------ |
|IN PROGRESS | Stat: dim in byte e num righe(!)          | Per il file in input da comando!!!    			|
||||
|IN PROGRESS | Stat: dim in byte e num righe(!)          | Per ogni file incluso          					|
||||
|IN PROGRESS | Stat: dim in byte e num righe(!)          | Per l'output finale            					|
||||
|IN PROGRESS | Trovare file da includere                 |1. solo file ".h" in CWD                          | Controllare: includere file che non esiste, file vuoto, inclusione doppia (A->B
									   A->C)
|            |										     |2. possibile inclusione annidata                  |
|            |                                           |3. Stat: numero di file inclusi                   |
||||
|DONE        | Produrre file con tutti gli include       |       |
||||
|TODO        | Output fare ridirezione >                 |       |
||||
|IN PROGRESS | Gestione Errori						     |       |
||||
|            | validate_file tenere o no                 |       |
||||
|TODO        | Caso di test sviluppato da noi            |       |

||||
|DONE        | remove_comments(FILE *p, struct)          |       |                                            
||||
|DONE        | check_variables(FILE *p, nomeFile, struct)|       |

DONE, IN PROGRESS, TODO.

# Sintesi myPreCompiler

## Sviluppare un applicazione che, dato un file contenente del codice C, lo elabori come segue
* risolva le direttive #include, ovvero includa il contenuto dei file argomento della direttiva #include;
* controlli se sono state dichiarate variabili con nome non valido, ovvero identificatori non validi (ad es. x-ray, two&four, 5brothers)
* elimini tutti i commenti;
* produca un file di output contenente il codice modificato, ovvero il file di input estenso con gli include e senza commenti;
* produca le statistiche di elaborazione riportate nella sezione "Specifiche"



## Assunzioni
Si puo' assumere che:
* i file inclusi mediante la direttiva #include siano memorizzati nella CWD. Non includere <>
* input sia costituito dal solo blocco di codice della funzione main e che non ci siano altre funzioni
* non vi dovete curare di trovare errori nel codice. 
* potete assumere che nel file di input, le direttive #include si trovino tutte all'inizio del file .c (ed analogamente in caso di inclusione annidata all'inizio dei file .h)



## Input: il programma prevede tre parametri di input 
* -i, --in per specificare il file di input
* -o --out per specificare il file di output
* -v, --verbose produrre o meno come output le statistiche di elaborazione

Il file di input e' un parametro obbligatorio. l'output, se non specificato, è prodotto su stdout (vedi sezione Output)
può essere utilizzata l'opzione -o, --out per specificare il file di output (vedi sezione Output).



## Output: 
* myPreCompiler -i nome_file_input.c > nome_file_output
prima di terminare il programma invia sullo stdout il risultato del processamento che viene ridirezionato nel file nome_file_output.



## Statistiche di elaborazione:
* numero di variabili controllate
* numero di errori rilevati (numero di variabili il cui nome non rispetta le regole di composizione di un identificatore valido)
* per ogni errore rilevato, nome del file in cui e' stato rilevato e numero di riga nel file. 
* numero di righe di commento eliminate
* numero di file inclusi
* per il file di input la dimensione in byte ed il numero di righe (pre processamento) (il PRIMA)
* per ogni file incluso dimensione in byte e numero di righe (pre processamento) (il PRIMA)
* numero di righe e dimensione dell'output (il DOPO)



## Gestire i seguenti errori (generati dal VOSTRO programma in fase di esecuzione)
* errore nei parametri di input, opzioni e relativi argomenti specificate da linea di comando
* errore di apertura dei file di input o specificati come argomento dell'include
* errore di chiusura file
* errore di lettura da file - ad esempio file vuoto o corrotto
* errore di scrittura su file
  
  
  
## Testing
* un caso di test sviluppato dai componenti del gruppo



