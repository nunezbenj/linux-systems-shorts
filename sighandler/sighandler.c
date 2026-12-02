/**
 * sigaction signal handling demo (AESD)
 * Catches SIGINT (Ctrl-C) and SIGTERM (kill -TERM), then exits.
 */

#include <signal.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <errno.h>
#include <unistd.h>

/* Set inside the signal handler, read in main. */
volatile sig_atomic_t caught_sigint  = 0;
volatile sig_atomic_t caught_sigterm = 0;

static void signal_handler( int signal_number )
{
    if( signal_number == SIGINT ) {
        caught_sigint = 1;
    } else if( signal_number == SIGTERM ) {
        caught_sigterm = 1;
    }
}

int main( int argc, char **argv )
{
    (void)argc;
    (void)argv;

    struct sigaction new_action;
    bool success = true;

    memset(&new_action, 0, sizeof(struct sigaction));
    new_action.sa_handler = signal_handler;

    if( sigaction(SIGTERM, &new_action, NULL) != 0 ) {
        printf("Error %d (%s) registering for SIGTERM\n", errno, strerror(errno));
        success = false;
    }
    if( sigaction(SIGINT, &new_action, NULL) != 0 ) {
        printf("Error %d (%s) registering for SIGINT\n", errno, strerror(errno));
        success = false;
    }

    if( success ) {
        printf("Waiting forever for a signal\n");
        pause();  /* returns as soon as a caught signal is handled */

        if( caught_sigint ) {
            printf("\nCaught SIGINT!\n");
        }
        if( caught_sigterm ) {
            printf("\nCaught SIGTERM!\n");
        }
    }

    return 0;
}
