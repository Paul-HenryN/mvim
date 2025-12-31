mvim: main.c editor.c file_io.c render.c
	gcc -Wall -Wextra -pedantic -o mvim main.c editor.c file_io.c render.c -lncurses