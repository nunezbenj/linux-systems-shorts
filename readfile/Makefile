CROSS_COMPILE ?=
CC      := $(CROSS_COMPILE)gcc
CFLAGS  := -g -O0 -Wall -Wextra -pedantic -D_POSIX_C_SOURCE=200809L
TARGETS := readfile readfile_simple

.PHONY: all clean

all: $(TARGETS)

%: %.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGETS)
