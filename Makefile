CC      = gcc
CFLAGS  = -O2 -Wall -Wextra -std=c11 -D_POSIX_C_SOURCE=199309L

all: sequencial paralelo

sequencial: sequencial.c comum.h
	$(CC) $(CFLAGS) -o $@ sequencial.c

paralelo: paralelo.c comum.h
	$(CC) $(CFLAGS) -fopenmp -o $@ paralelo.c

clean:
	rm -f sequencial paralelo
