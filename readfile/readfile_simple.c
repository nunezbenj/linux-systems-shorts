#include <stdio.h>     // For printf
#include <fcntl.h>     // For open, O_RDONLY, O_CREAT
#include <unistd.h>    // For read, close
#include <errno.h>     // For errno
#include <string.h>    // For strerror

int main(int argc, char **argv) {

    int rc=-1;
    if( argc != 2 ) {
        printf("Usage: %s <filename>\n",argv[0]);
        printf("The file specified as \"filename\" will be created with zero size if it does not exist.\n");
    } else {
        const char *filename = argv[1];
        int fd=open(filename, O_RDONLY|O_CREAT, S_IRUSR|S_IRGRP|S_IROTH);
        char buff[1];
        if( fd == -1 ) {
            printf("Error opening %s\n",filename);
        } else {
            int readlen = read(fd,buff,1);
            rc = 0;
            if( readlen == -1 ) {
                printf("Error with read(), errno is %d (%s)\n",errno,strerror(errno));
                rc = -1;
            }
            if( readlen != 0 ) {
                printf("Read %d bytes, first byte was %c\n",readlen,buff[0]);
            } else {
                printf("Read 0 bytes (empty file)\n");
            }
            close(fd);
        }
    }
    return rc;
}

