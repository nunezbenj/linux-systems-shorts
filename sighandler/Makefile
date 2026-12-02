CROSS_COMPILE ?=
CC      := $(CROSS_COMPILE)gcc
CFLAGS  := -g -O0 -Wall -Wextra
TARGET  := sighandler

.PHONY: all clean

all: $(TARGET)

$(TARGET): sighandler.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGET) core core.*
