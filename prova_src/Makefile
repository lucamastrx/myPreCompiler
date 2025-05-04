# Genera il programma prova compilandolo in modalità debug
prova: main.c parse_file.c parse_file.h check_var.c check_var.h statistics.c statistics.h
	gcc -ggdb -O0 -Wall main.c parse_file.c check_var.c statistics.c -o prova

# Effettua il test del programma confrontando gli output con quelli precedentemente salvati con make stat
test: prova
	./prova 0 1>test1.out 2>test1stat.out
	diff test1.out test1std.out
	diff test1stat.out test1statstd.out

# Genera gli output da utilizzare nei test
stat: prova
	./prova 0 1>test1std.out 2>test1statstd.out
	