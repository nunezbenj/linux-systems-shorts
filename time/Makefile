CROSS_COMPILE ?=
CC      := $(CROSS_COMPILE)gcc
CFLAGS  := -g -O0 -Wall -Wextra
TARGET  := r4 

.PHONY: all clean

all: $(TARGET)

$(TARGET): r4_sleep.c
	$(CC) $(CFLAGS) -o $@ $< -lrt -pthread

clean:
	rm -f $(TARGET) core core.*
