CROSS_COMPILE ?=
CC      := $(CROSS_COMPILE)gcc
CFLAGS  := -g -O0 -Wall -Wextra -pedantic -D_POSIX_C_SOURCE=200809L
TARGET  := timer_thread

.PHONY: all clean

all: $(TARGET)

# needs POSIX timers and threads
$(TARGET): timer_thread.c
	$(CC) $(CFLAGS) -o $@ $< -pthread -lrt

clean:
	rm -f $(TARGET)
