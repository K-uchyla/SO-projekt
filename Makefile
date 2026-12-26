CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGETS = kierownik kasjer

all: $(TARGETS)

kierownik: kierownik.c common.h
	$(CC) $(CFLAGS) kierownik.c -o kierownik

kasjer: kasjer.c common.h
	$(CC) $(CFLAGS) kasjer.c -o kasjer

clean:
	rm -f $(TARGETS)