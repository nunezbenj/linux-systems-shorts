// bufferoverrun.c  —  AESD / ECEA 5306 demo
// What a buffer overrun does to the stack (the slide's strcpy example).
//
//   make                      # builds with canary OFF so the smash is visible
//   ./bufferoverrun Ben       # fits -> normal
//   ./bufferoverrun $(printf 'A%.0s' {1..24})   # clobbers adjacent local
//   ./bufferoverrun $(printf 'A%.0s' {1..64})   # overwrites the return address
//
#include <stdio.h>
#include <string.h>

void dangerous_func(char *name)
{
    volatile unsigned int watch = 0x11223344;  // adjacent local to watch get clobbered
    char toosmall[16];                          // deliberately tiny

    printf("before copy: watch = 0x%08x\n", watch);
    strcpy(toosmall, name);                     // the bug: no bounds check
    printf("after  copy: toosmall = \"%s\"\n", toosmall);
    printf("after  copy: watch    = 0x%08x\n", watch);
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("usage: %s <name>\n", argv[0]);
        return 1;
    }
    dangerous_func(argv[1]);
    printf("main: returned cleanly\n");
    return 0;
}
