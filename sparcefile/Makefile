CROSS_COMPILE ?=
CC      := $(CROSS_COMPILE)gcc
CFLAGS  := -g -O0 -Wall -Wextra -pedantic -D_POSIX_C_SOURCE=200809L
TARGET  := sparcefile

.PHONY: all clean

all: $(TARGET)

$(TARGET): sparcefile.c
	$(CC) $(CFLAGS) -o $@ $<

# "sparce" is the large output file the demo creates
clean:
	rm -f $(TARGET) sparce
