
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include "statistics.h"
#include "parse_file.h"

int main(int argc, char const *argv[])
{
    statistics statistics_data = {0, 0, NULL};

    // a seconda dei flag capisco dove lo devo scrivere
    if (argc < 2) {
        printf("Il programma ha bisogno di un argomento: 0 per stdout, 1 per stderr, 2 per output su output_test1.c\n");
        return 1;
    }
    int flag = atoi(argv[1]); // 0 scrive su stdout, 1 su stderr, 2 su filename
    char *filename_input = "../test/test1/test1.c"; // dovrebbe essere passato da terminale

    char *filename = "output_test1.c"; // dovrebbe essere passato da terminale

    FILE *fd;

    // TODO: getopt invece dello switch
    switch(flag) {
        case 0:
            fd = stdout;
            break;
        case 1:
            fd = stderr;
            break;
        case 2:
            fd = fopen(filename, "w+");
            break;
        default:
            printf("Error flag\n");
            return -1;
    }

    // a partire de filename_input legge i file e li processa simulando anche un include    
    parse_file(filename_input, fd, &statistics_data);
    
    statistics_print(&statistics_data);

    return 0;
}

