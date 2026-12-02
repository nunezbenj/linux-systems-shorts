#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec req = { .tv_sec = 0, .tv_nsec = 250 * 1000000L }; // 250ms
    nanosleep(&req, NULL);
    printf("Slept ~250 ms\n");
    return 0;
}
