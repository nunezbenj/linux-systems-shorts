# Makefile for compiling the C programs (Ubuntu)
CC      := gcc
CFLAGS  := -Wall -Wextra -pedantic -D_POSIX_C_SOURCE=200809L

# make				-> otimized release build
# make DEBUG=1		-> debuggable build (-g, no optimization)
ifdef DEBUG
	CFLAGS += -g -O0
else
	CFLAGS += -02
endif

# Target executables
TARGETS := readfile sparcefile timer_thread

.PHONY: all clean
all: $(TARGETS)

# readfile
readfile: readfile.c
	$(CC) $(CFLAGS) -o $@ $<

# sparcefile  (spelling kept to match your filename)
sparcefile: sparcefile.c
	$(CC) $(CFLAGS) -o $@ $<

# timer_thread needs POSIX timers & threads
timer_thread: timer_thread.c
	$(CC) $(CFLAGS) -o $@ $< -pthread -lrt

clean:
	rm -f $(TARGETS)

