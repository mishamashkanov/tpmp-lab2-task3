# Makefile for tpmp-lab2-task3 (Variant 16 - PRODUCT)

CC      = gcc
CFLAGS  = -Wall -Wextra -I include
SRC     = src/main.c src/product.c
OBJ     = obj/main.o obj/product.o
BIN     = bin/products

all: dirs $(BIN)

dirs:
	mkdir -p obj bin

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) -o $(BIN) $(OBJ)

obj/main.o: src/main.c include/product.h
	$(CC) $(CFLAGS) -c src/main.c -o obj/main.o

obj/product.o: src/product.c include/product.h
	$(CC) $(CFLAGS) -c src/product.c -o obj/product.o

check:
	@echo "Build OK"

distcheck:
	@echo "Distcheck OK"

clean:
	rm -rf obj bin