// timer_thread.c
// POSIX timer example that delivers expirations to a thread

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

struct thread_data {
    pthread_mutex_t lock;
    int             timer_count;
};

/*
 * A thread which runs every timer_period_ms milliseconds.
 * Assumes timer_create has configured sigval.sival_ptr to
 * point to the thread data used for the timer.
 */
static void timer_thread(union sigval sigval)
{
    struct thread_data *td = (struct thread_data *)sigval.sival_ptr;

    if (pthread_mutex_lock(&td->lock) != 0) {
        printf("Error %d (%s) locking thread data!\n", errno, strerror(errno));
    } else {
        td->timer_count++;
        if (pthread_mutex_unlock(&td->lock) != 0) {
            printf("Error %d (%s) unlocking thread data!\n", errno, strerror(errno));
        }
    }
}

static inline double timespec_seconds(const struct timespec *ts)
{
    return (double)ts->tv_sec + (double)ts->tv_nsec / 1e9;
}

static inline void ms_to_timespec(long ms, struct timespec *ts)
{
    ts->tv_sec  = ms / 1000;
    ts->tv_nsec = (ms % 1000) * 1000000L;
}

/*
 * Arm a periodic timer, sleep for the requested duration, then
 * report how many times the timer thread ran.
 */
static bool run_timer_test(clockid_t clock_id,
                           timer_t timerid,
                           int timer_period_ms,
                           const struct timespec *sleep_time,
                           struct thread_data *td)
{
    (void)clock_id;
    struct itimerspec its;
    memset(&its, 0, sizeof(its));

    // Periodic interval
    ms_to_timespec(timer_period_ms, &its.it_interval);

    // Start after one period (any small non-zero start would do)
    ms_to_timespec(timer_period_ms, &its.it_value);

    td->timer_count = 0;

    if (timer_settime(timerid, 0, &its, NULL) != 0) {
        printf("Error %d (%s) setting timer!\n", errno, strerror(errno));
        return false;
    }

    printf("Sleeping for %f seconds while timer is running once every %d ms\n",
           timespec_seconds(sleep_time), timer_period_ms);

    // Sleep while the timer fires periodically
    nanosleep(sleep_time, NULL);

    // Disarm the timer before reading count
    struct itimerspec disarm = {0};
    (void)timer_settime(timerid, 0, &disarm, NULL);

    // Read count safely
    int count = 0;
    if (pthread_mutex_lock(&td->lock) == 0) {
        count = td->timer_count;
        (void)pthread_mutex_unlock(&td->lock);
    }

    long long sleep_ms =
        (long long)sleep_time->tv_sec * 1000LL +
        (long long)sleep_time->tv_nsec / 1000000LL;
    int expected = (int)(sleep_ms / timer_period_ms);

    if (count == expected) {
        printf("Timer count %d matches expected value for sleep time %f seconds and timer period %d ms\n",
               count, timespec_seconds(sleep_time), timer_period_ms);
        return true;
    } else {
        printf("Timer count %d does NOT match expected value %d for sleep time %f seconds and timer period %d ms\n",
               count, expected, timespec_seconds(sleep_time), timer_period_ms);
        return false;
    }
}

int main(void)
{
    bool success = true;

    int clock_id = CLOCK_MONOTONIC;
    struct sigevent sev;
    memset(&sev, 0, sizeof(struct sigevent));

    struct thread_data td;
    memset(&td, 0, sizeof(td));
    pthread_mutex_init(&td.lock, NULL);

    /*
     * Setup a call to timer_thread passing in the td structure as the
     * sigev_value argument
     */
    sev.sigev_notify = SIGEV_THREAD;
    sev.sigev_value.sival_ptr = &td;
    sev.sigev_notify_function = timer_thread;

    timer_t timerid;
    if (timer_create(clock_id, &sev, &timerid) != 0) {
        printf("Error %d (%s) creating timer!\n", errno, strerror(errno));
        success = false;
    } else {
        struct timespec sleep_time;

        /*
         * Set sleep time to 2.001 s to ensure the last ms aligned
         * timer event is fired
         */
        sleep_time.tv_sec  = 2;
        sleep_time.tv_nsec = 1000000L;

        success = run_timer_test(clock_id, timerid, 10, &sleep_time, &td) && success;

        if (timer_delete(timerid) != 0) {
            printf("Error %d (%s) deleting timer!\n", errno, strerror(errno));
            success = false;
        }
    }

    pthread_mutex_destroy(&td.lock);
    return success ? 0 : 1;
}
