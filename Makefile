CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -g
SAN     = -fsanitize=address

SRCS    = main.c editor.c display.c normal.c insert.c insert_mode.c motion.c search.c command.c \
          fileio.c buffer.c undo.c
OBJS    = $(SRCS:.c=.o)

.PHONY: all clean asan unit-tests test

all: minivim

minivim: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@

%.o: %.c $(wildcard *.h)
	$(CC) $(CFLAGS) -c $< -o $@

asan: $(SRCS)
	$(CC) $(CFLAGS) $(SAN) $(SRCS) -o minivim_asan

unit-tests:
	$(CC) $(CFLAGS) $(SAN) buffer.c buffer_test2.c -o buffer_test2
	$(CC) $(CFLAGS) $(SAN) buffer.c split_test.c -o split_test
	$(CC) $(CFLAGS) $(SAN) buffer.c clone_test.c -o clone_test
	$(CC) $(CFLAGS) $(SAN) buffer.c insert.c insert_test.c -o insert_test
	$(CC) $(CFLAGS) $(SAN) buffer.c fileio.c command.c command_test.c -o command_test
	./buffer_test2 > /dev/null
	./split_test > /dev/null
	./clone_test > /dev/null
	./insert_test > /dev/null
	./command_test > /dev/null
	@echo "unit tests: OK"

test: minivim
	sh tests/run_tests.sh

clean:
	rm -f $(OBJS) minivim minivim_asan buffer_test2 split_test clone_test \
	      insert_test command_test fileio_test cmd_test.txt