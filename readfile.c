#include <stdio.h>     // For printf
#include <fcntl.h>     // For open, O_RDONLY, O_CREAT, O_NONBLOCK
#include <unistd.h>    // For read, close
#include <errno.h>     // For errno
#include <string.h>    // For strerror
#include <signal.h>    // For signal handling

volatile sig_atomic_t keep_running = 1;

void handle_sigint(int sig) {
    (void)sig;  // Suppress unused parameter warning
    keep_running = 0;
}

int main(int argc, char **argv) {

    int rc = -1;
    if (argc < 2 || argc > 3) {
        printf("Usage: %s <filename> [nonblocking]\n", argv[0]);
        printf("The file specified as \"filename\" will be created with zero size if it does not exist.\n");
        printf("If the optional argument \"nonblocking\" is provided, the file will be opened in non-blocking mode.\n");
    } else {
        signal(SIGINT, handle_sigint);

        const char *filename = argv[1];
        int flags = O_RDONLY | O_CREAT;
        if (argc == 3 && strcmp(argv[2], "nonblocking") == 0) {
            flags |= O_NONBLOCK;
            printf("Using nonblocking mode as specified by argument\n");
        }
        int fd = open(filename, flags, S_IRUSR | S_IRGRP | S_IROTH);
        char buff[1];
        if (fd == -1) {
            printf("Error opening %s\n", filename);
        } else {
            if (flags & O_NONBLOCK) {
                printf("Opening pipe in nonblocking mode\n");
            }

            while (keep_running) {
                int readlen = read(fd, buff, 1);
                if (readlen == -1) {
                    if (errno == EAGAIN) {
                        printf("EAGAIN returned from read(), no data available to read\n");
                    } else {
                        printf("Error with read(), errno is %d (%s)\n", errno, strerror(errno));
                        rc = -1;
                        break;
                    }
                } else if (readlen > 0) {
                    printf("Read %d bytes, first byte was %c\n", readlen, buff[0]);
                } else if (readlen == 0) {
                    printf("Read 0 bytes (empty file)\n");
                }
                usleep(2000000);  // Sleep for 2000 milliseconds before next read attempt
            }
            close(fd);
        }
    }
    return rc;
}
