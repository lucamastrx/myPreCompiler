CC = gcc
CFLAGS = -Wall -Wextra -Iutils -Iinput -Iinclude -Ivariables -Istatistics



prova: main.c include/include_func.c include/include_func.h variables/check_var.c variables/check_var.h statistics/statistics.c statistics/statistics.h input/input_handler.c input/input_handler.h utils/file_utils.c utils/file_utils.h comments/comments_remover.c comments/comments_remover.h
	gcc -ggdb -O0 -Wall main.c include/include_func.c variables/check_var.c statistics/statistics.c input/input_handler.c utils/file_utils.c comments/comments_remover.c -o prova
	