CC = gcc
CFLAGS = -Wall -std=c99 -Iinclude
LDFLAGS = -lraylib -lm -ldl -lpthread -lGL -lrt -lX11
SRC_DIR = src
SRC = $(shell find $(SRC_DIR) -name '*.c')
OUT = game

.PHONY: all build run clean test

all: build

build:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT) $(LDFLAGS)

run: build
	./$(OUT)

clean:
	rm -f $(OUT)

test:
	@echo "No tests defined yet."
