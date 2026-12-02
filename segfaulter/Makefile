# Makefile for segfaulter
# Supports native and cross compilation.
#   make                                  -> native build (uses gcc)
#   make CROSS_COMPILE=aarch64-linux-gnu- -> cross build for target

CROSS_COMPILE ?= aarch64-none-linux-gnu-
CC      := $(CROSS_COMPILE)gcc
CFLAGS  := -g -O0 -Wall -Wextra
TARGET  := segfaulter

.PHONY: all clean

all: $(TARGET)

$(TARGET): segfaulter.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGET) core core.*
