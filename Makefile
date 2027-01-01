CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -D_XOPEN_SOURCE=700

TARGETS = kierownik kasjer

all: $(TARGETS)

kierownik: kierownik.c logger.c common.h logger.h
	$(CC) $(CFLAGS) kierownik.c logger.c -o kierownik

kasjer: kasjer.c logger.c common.h logger.h
	$(CC) $(CFLAGS) kasjer.c logger.c -o kasjer

clean:
	rm -f $(TARGETS)