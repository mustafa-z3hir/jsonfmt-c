CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra

all: jsonfmt

jsonfmt: src/main.c
	$(CC) $(CFLAGS) -o jsonfmt src/main.c

clean:
	rm -f jsonfmt jsonfmt.exe
