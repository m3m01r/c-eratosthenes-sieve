# 	Makefile
# 	Řešení IJC-DU1, příklad a), 21.3.2024
# 	Autor: Tasmassys Danil, xtasmad00, FIT
# 	Přeloženo: gcc 11.4
# 	     


BIT32 = 
CC = gcc
CFLAGS = -O2  -g -std=c11 -pedantic -Wall -Wextra -fsanitize=address
LDFLAGS = -lm $(BIT32)

SRCS = eratosthenes.c error.c primes.c
OBJS = $(SRCS:.c=.o)
OBJS2 = $(SRCS:.c=-i.o)

SRCS1 = error.c no-comment.c
OBJS1 = $(SRCS1:.c=.o)

all: 	primes primes-i no-comment

primes: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

primes-i: $(OBJS2)
	$(CC) $(CFLAGS) -DUSE_INLINE -o $@ $^ $(LDFLAGS)

no-comment: $(OBJS1)
	$(CC) $(CFLAGS) -o $@ $^ 

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $< $(LDFLAGS)

%-i.o: %.c
	$(CC) $(CFLAGS) -DUSE_INLINE -c -o $@ $< $(LDFLAGS)

clean: 
	@ rm -f no-comment primes primes-i $(OBJS) $(OBJS1) $(OBJS2)

run: 	primes primes-i
	./primes
	./primes-i

zip:
	zip xtasmad00.zip *.c *.h Makefile
