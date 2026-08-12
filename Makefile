# Makefile for Memory Matrix Game
CC = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = MemoryMatrix

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe
