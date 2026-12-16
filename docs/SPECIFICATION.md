# myPreCompiler
## Sviluppare un applicazione che, dato un file contenente del codice C, lo elabori come segue
1) risolva le direttive #include, ovvero includa il contenuto dei file argomento della direttiva #include;
2) controlli se sono state dichiarate variabili con nome non valido, ovvero identificatori non validi (ad es. x-ray, two&four, 5brothers)
3) elimini tutti i commenti;
4) produca un file di output contenente il codice modificato, ovvero il file di input estenso con gli include e senza commenti;
5) produca le statistiche di elaborazione riportate nella sezione "Specifiche"

## Assunzioni
Si puo' assumere che:
1) i file inclusi mediante la direttiva #include siano memorizzati nella CWD
2) il file contenente il codice C fornito come input sia costituito dal solo blocco di codice della funzione main e che non ci siano altre funzioni
3) che tutte le variabili locali siano dichiarate all'inizio della funzione main in righe contigue e che le variabili globali siano dichiarate prima del main in righe contigue;
non vi dovete curare di trovare errori nel codice. Come specificato nelle Assunzioni, potete completare l'analisi della corrette delle variabili come termina il blocco di codice in cui sono dichiarate le variabili.
4) i tipi di dato usati nella dichiarazione delle variabili sono corretti;
5) potete assumere che nel file di input, le direttive #include si trovino tutte all'inizio del file .c (ed analogamente in caso di inclusione annidata all'inizio dei file .h)

## Specifiche
### 1) Input: il programma prevede tre parametri di input 
* -i, --in (notazione doppio trattino) per specificare il file di input
* -o --out (notazione doppio trattino) per specificare il file di output
* -v, --verbose (notazione doppio trattino) per produrre o meno come output le statistiche di elaborazione

Il file di input, ovvero il file contenente il codice C da processare, e' un parametro obbligatorio e puo' essere passato come argomento dell'opzione -i o --in. Ad esempio 
* myPreCompiler nome_file_input.c
  
in questo caso il file nome_file_input.c verra' processato dal programma e l'output prodotto su stdout (vedi sezione Output)

* myPreCompiler -i nome_file_input.c 
* myPreCompile --in=nome_file_input.c

in questo caso il file nome_file_input.c verra' processato dal programma e potra' essere utilizzata l'opzione -o, --out per specificare il file di output (vedi sezione Output).

### 2) Output: devono essere previste due modalita' di output. Nella prima, viene specificato come parametro di input del programma il nome del file di output quale argomento dell'opzione -o, --out. Nella seconda, se l'opzione -o non viene usata, il risultato del processamento del file di input viene inviato allo stdout.

Esempi di esecuzione

* myPreCompiler -i nome_file_input.c -o nome_file_output

al termine del programma, il file nome_file_output conterra' il codice processato.
* myPreCompiler -i nome_file_input.c
* myPreCompiler nome_file_input.c
  
prima di terminare il programma invia su stdout il risultato del processamento
* myPreCompiler -i nome_file_input.c > nome_file_output
  
prima di terminare il programma invia sullo stdout il risultato del processamento che viene ridirezionato nel file nome_file_output.

## Il programma myPreCompiler deve altresi' poter restituire come risultato, sullo standard output, le seguenti statistiche di elaborazione:
* numero di variabili controllate
* numero di errori rilevati. il "numero di errori rilevati" specificato come "statistiche di elaborazione:" fa riferimento al numero di variabili il cui nome non rispetta le regole di composizione di un identificatore valido.
* per ogni errore rilevato, nome del file in cui e' stato rilevato e numero di riga nel file. 
* numero di righe di commento eliminate
* numero di file inclusi
* per il file di input la dimensione in byte ed il numero di righe (pre processamento) (il PRIMA)
* per ogni file incluso dimensione in byte e numero di righe (pre processamento) (il PRIMA)
* numero di righe e dimensione dell'output (il DOPO)

L'output sopra riportato deve poter essere abilitato/disabilitato mediante l'opzione -v, --verbose. Ad esempio
* myPreCompiler -v -i nome_file_input.c -o nome_file_output

restituisce sullo standard output le statistiche sopra menzionate, mentre 
* myPreCompiler -i nome_file_input.c -o nome_file_output

non produce sullo standard output le statistiche sopra menzionate

(Opzionale: Restituire le statistiche di elaborazione sullo standard error invece che sullo standard output in modo da poter ridirezionare il file processato e le statistiche di elaborazione su due file diversi quando si seleziona la seconda modalità di output)

## 3) Errori
L'applicazione sviluppata deve gestire i seguenti errori
gli errori menzionati in questa sezione, e che dovete gestire, sono eventuali errori che  generati dal vostro programma in fase di esecuzione, ad esempio quando aprire un file di input o quando chiudete un file di output.
* errore nei parametri di input, opzioni e relativi argomenti specificate da linea di comando
* errore di apertura dei file di input o specificati come argomento dell'include
* errore di chiusura file
* errore di lettura da file - ad esempio file vuoto o corrotto
* errore di scrittura su file
  
## 4) Struttura del programma e uso della memoria
* Il programma non deve essere monolotico ma composto da un main e varie funzioni che sviluppano le funzinalita' principali e funzionalita' di supporto.
* Il programma deve essere organizzato in almeno tre file: un file contenente il main, almeno un file contenente le funzioni, ed almeno un header file.
* Nella scelta delle strutture dati deve essere privilegiata l'allocazione dinamica della memoria
* In sede di esame il codice deve essere compilato da linea di comando usando il gcc.
  
## 5) Testing
Deve essere provato il funzionamento del programma attraverso
* un pool di file fornito dal docente
* un caso di test sviluppato dai componenti del gruppo
  
