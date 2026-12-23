CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -g
SAN     = -fsanitize=address

SRCS    = main.c editor.c display.c normal.c insert.c command.c \
          fileio.c buffer.c undo.c
OBJS    = $(SRCS:.c=.o)

.PHONY: all clean asan unit-tests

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
	$(CC) $(CFLAGS) $(SAN) buffer.c fileio.c fileio_test.c -o fileio_test
	$(CC) $(CFLAGS) $(SAN) buffer.c fileio.c command.c command_test.c -o command_test
	$(CC) $(CFLAGS) $(SAN) buffer.c insert.c insert_test.c -o insert_test
	./buffer_test2 && ./split_test && ./insert_test

clean:
	rm -f $(OBJS) minivim minivim_asan buffer_test2 split_test \
	      fileio_test command_test insert_test