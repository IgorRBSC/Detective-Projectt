CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g
SRC = src/main.c src/binary_tree.c src/bst.c src/hash_table.c
OBJ = $(SRC:.c=.o)
TARGET = detective_quest

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
