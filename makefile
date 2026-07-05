prog:main.o minmap.o
	gcc main.o minmap.o  -lSDL -lSDL_image -lSDL_ttf -lSDL_mixer -lm -o prog -g

main.o:main.c
	gcc -c main.c -g

minmap.o:minmap.c
	gcc -c minmap.c -g