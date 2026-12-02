# Top-level Makefile: builds the loose demos here and recurses into each
# snippet directory.
#   make             -> debug build (-g -O0), what the VS Code configs expect
#   make RELEASE=1   -> optimized build (-O2) for the loose demos
#   make clean       -> remove binaries here and in every subdirectory
CROSS_COMPILE ?=
CC      := $(CROSS_COMPILE)gcc
CFLAGS  := -Wall -Wextra -pedantic -D_POSIX_C_SOURCE=200809L

ifdef RELEASE
CFLAGS += -O2
else
CFLAGS += -g -O0
endif

TARGETS := readfile readfile_simple sparcefile timer_thread
SUBDIRS := buffer-overrun segfaulter sighandler time

.PHONY: all clean $(SUBDIRS)
all: $(TARGETS) $(SUBDIRS)

$(SUBDIRS):
	$(MAKE) -C $@ CROSS_COMPILE=$(CROSS_COMPILE)

readfile: readfile.c
	$(CC) $(CFLAGS) -o $@ $<

readfile_simple: readfile_simple.c
	$(CC) $(CFLAGS) -o $@ $<

# sparcefile (spelling kept to match the filename)
sparcefile: sparcefile.c
	$(CC) $(CFLAGS) -o $@ $<

# timer_thread needs POSIX timers and threads
timer_thread: timer_thread.c
	$(CC) $(CFLAGS) -o $@ $< -pthread -lrt

clean:
	rm -f $(TARGETS)
	for d in $(SUBDIRS); do $(MAKE) -C $$d clean; done
