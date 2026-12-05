CC     = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2

backtracking: src/backtracking.c
	$(CC) $(CFLAGS) -o $@ $<

run: backtracking
	./backtracking

demo: backtracking
	./backtracking -v

clean:
	rm -f backtracking backtracking.exe

.PHONY: run demo clean
