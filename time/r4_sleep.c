#include <stdio.h>
#include <signal.h>   // union sigval / struct sigevent
#include <time.h>
#include <string.h>

static void on_expiry(union sigval sv) {
    int *count = (int *)sv.sival_ptr;   // the pointer we handed the timer
    (*count)++;
}

int main(void) {
    int count = 0;

    struct sigevent sev;
    memset(&sev, 0, sizeof(sev));
    sev.sigev_notify          = SIGEV_THREAD;   // call a function in a thread
    sev.sigev_notify_function = on_expiry;
    sev.sigev_value.sival_ptr = &count;         // passed to the callback

    timer_t timerid;
    timer_create(CLOCK_MONOTONIC, &sev, &timerid);

    struct itimerspec its;
    memset(&its, 0, sizeof(its));
    its.it_value.tv_nsec    = 100 * 1000000L;
    its.it_interval.tv_nsec = 100 * 1000000L;
    timer_settime(timerid, 0, &its, NULL);

    struct timespec one = { .tv_sec = 1, .tv_nsec = 0 };
    nanosleep(&one, NULL);   // NOT interrupted — no signal fires

    timer_delete(timerid);
    printf("Got %d expiries\n", count);  // 10
    return 0;
}
