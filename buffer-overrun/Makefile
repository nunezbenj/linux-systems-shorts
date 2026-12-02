CFLAGS ?= -g -O0 -fno-stack-protector

bufferoverrun: bufferoverrun.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f bufferoverrun
