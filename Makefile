CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
OBJS = main.o central.o instalacao.o chamado.o equipe.o tipos.o

all: central gerador

central: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

gerador: gerador.o
	$(CC) $(CFLAGS) -o $@ gerador.o

%.o: %.c
	$(CC) $(CFLAGS) -c $<

main.o central.o: central.h instalacao.h chamado.h equipe.h tipos.h
instalacao.o: instalacao.h tipos.h
chamado.o: chamado.h tipos.h
equipe.o: equipe.h chamado.h tipos.h
tipos.o: tipos.h

test: all
	./gerador 30 4 25 1 > teste.txt
	valgrind --leak-check=full --error-exitcode=1 ./central < teste.txt > /dev/null

clean:
	rm -f *.o central gerador teste.txt

.PHONY: all test clean
