CC = gcc
CFLAGS = -Wall -Wextra -Werror

SRC = src/*.c
OUT = build/main

all: build
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

build:
	mkdir -p build

clean:
	rm -f $(OUT)
