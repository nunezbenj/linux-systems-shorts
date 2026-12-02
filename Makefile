# Top-level Makefile: every snippet lives in its own directory.
#   make         -> build all snippets (debug builds, -g -O0)
#   make clean   -> remove binaries in every directory
CROSS_COMPILE ?=
SUBDIRS := buffer-overrun readfile segfaulter sighandler sparcefile time timer_thread

.PHONY: all clean $(SUBDIRS)

all: $(SUBDIRS)

$(SUBDIRS):
	$(MAKE) -C $@ CROSS_COMPILE=$(CROSS_COMPILE)

clean:
	for d in $(SUBDIRS); do $(MAKE) -C $$d clean; done
