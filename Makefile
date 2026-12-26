CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -g -Iinclude
SAN     = -fsanitize=address

SRCS    = $(addprefix src/, main.c editor.c display.c normal.c insert.c \
          insert_mode.c command.c fileio.c buffer.c undo.c motion.c search.c)
OBJS    = $(SRCS:.c=.o)
B       = src/buffer.c
T       = unit_tests

.PHONY: all clean asan unit-tests test

all: minivim

minivim: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@

src/%.o: src/%.c $(wildcard include/*.h)
	$(CC) $(CFLAGS) -c $< -o $@

asan: $(SRCS)
	$(CC) $(CFLAGS) $(SAN) $(SRCS) -o minivim_asan

unit-tests:
	$(CC) $(CFLAGS) $(SAN) $(B) $(T)/buffer_test2.c -o buffer_test2
	$(CC) $(CFLAGS) $(SAN) $(B) $(T)/split_test.c -o split_test
	$(CC) $(CFLAGS) $(SAN) $(B) $(T)/clone_test.c -o clone_test
	$(CC) $(CFLAGS) $(SAN) $(B) src/insert.c $(T)/insert_test.c -o insert_test
	$(CC) $(CFLAGS) $(SAN) $(B) src/fileio.c src/command.c $(T)/command_test.c -o command_test
	$(CC) $(CFLAGS) $(SAN) $(B) src/undo.c $(T)/undo_test.c -o undo_test
	./buffer_test2 > /dev/null
	./split_test > /dev/null
	./clone_test > /dev/null
	./insert_test > /dev/null
	./command_test > /dev/null
	./undo_test > /dev/null
	@echo "unit tests: OK"

test: minivim
	sh tests/run_tests.sh

clean:
	rm -f $(OBJS) minivim minivim_asan buffer_test2 split_test clone_test \
	      insert_test command_test undo_test fileio_test cmd_test.txt
