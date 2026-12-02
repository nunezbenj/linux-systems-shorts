CROSS_COMPILE ?=
CC      := $(CROSS_COMPILE)gcc
CFLAGS  := -g -O0 -Wall -Wextra
TARGETS := r1_sleep r2_sleep r3_sleep r4_sleep

.PHONY: all clean

all: $(TARGETS)

%: %.c
	$(CC) $(CFLAGS) -o $@ $< -lrt -pthread

clean:
	rm -f $(TARGETS) r4 core core.*
