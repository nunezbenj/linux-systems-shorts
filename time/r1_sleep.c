#include <stdio.h>
#include <time.h>
#include <unistd.h>

static double elapsed(struct timespec a, struct timespec b) {
    return (b.tv_sec - a.tv_sec) + (b.tv_nsec - a.tv_nsec) / 1e9;
}

int main(void) {
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    sleep(2);
    clock_gettime(CLOCK_MONOTONIC, &end);
    printf("Slept for %.4f seconds\n", elapsed(start, end));
    return 0;
}
