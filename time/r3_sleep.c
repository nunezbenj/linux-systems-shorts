#include <stdio.h>
#include <signal.h>
#include <time.h>
#include <string.h>

volatile sig_atomic_t tick_count = 0;
static void on_tick(int signo) { (void)signo; tick_count++; }

// Sleep the FULL duration even if signals keep interrupting.
static void sleep_full(struct timespec req) {
    struct timespec rem;
    while (nanosleep(&req, &rem) != 0)  // interrupted by a signal?
        req = rem;                      // resume with the leftover time
}

int main(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_tick;
    sigaction(SIGALRM, &sa, NULL);

    struct sigevent sev;
    memset(&sev, 0, sizeof(sev));
    sev.sigev_notify = SIGEV_SIGNAL;   // deliver via a signal
    sev.sigev_signo  = SIGALRM;        // ...SIGALRM specifically

    timer_t timerid;
    timer_create(CLOCK_MONOTONIC, &sev, &timerid);

    struct itimerspec its;
    memset(&its, 0, sizeof(its));
    its.it_value.tv_nsec    = 100 * 1000000L;  // first fire: 100ms
    its.it_interval.tv_nsec = 100 * 1000000L;  // repeat every 100ms
    timer_settime(timerid, 0, &its, NULL);

    struct timespec one = { .tv_sec = 1, .tv_nsec = 0 };
    sleep_full(one);

    timer_delete(timerid);
    printf("Got %d ticks\n", tick_count);  // 10
    return 0;
}
