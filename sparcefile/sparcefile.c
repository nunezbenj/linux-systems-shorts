#include <stdio.h>     // For printf
#include <stdlib.h>    // For strtol
#include <fcntl.h>     // For open, O_CREAT, O_RDWR
#include <unistd.h>    // For close
#include <errno.h>     // For errno
#include <string.h>    // For strerror
#include <stdint.h>    // For uint32_t#include <stdio.h>

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <filename> <size>\n", argv[0]);
        return -1;
    }

    const char *filename = argv[1];
    long int size = strtol(argv[2], NULL, 0);
    int fd = open(filename, O_CREAT | O_RDWR, S_IRUSR | S_IRGRP | S_IROTH);
    
    if (fd == -1) {
        printf("Error opening file: %s\n", strerror(errno));
        return -1;
    }

    off_t ret = lseek(fd, size, SEEK_END);
    if (ret == -1) {
        printf("Error seeking in file: %s\n", strerror(errno));
        close(fd);
        return -1;
    }

    uint32_t value = 0;
    ssize_t bytes_written = write(fd, &value, sizeof(value));
    if (bytes_written == -1) {
        printf("Error writing to file: %s\n", strerror(errno));
        close(fd);
        return -1;
    } else if (bytes_written != sizeof(value)) {
        printf("Unexpected short write: %ld bytes\n", bytes_written);
        close(fd);
        return -1;
    }

    printf("Created sparse file %s with size %ld\n", filename, size);
    close(fd);
    return 0;
}

