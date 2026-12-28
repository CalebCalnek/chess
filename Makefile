CC = gcc
CFLAGS = -Wall -g -I. -std=c99 -pedantic
LDFLAGS = -lncursesw -lreadline

SRC = $(wildcard src/*.c)
OBJ = $(SRC:src/%.c=build/%.o)

.PHONY: all clean

all: chess

clean:
	rm -rf chess build

build:
	mkdir -p build

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

chess: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@ $(LDFLAGS)
