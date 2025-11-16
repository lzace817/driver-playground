#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <errno.h>

#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    int fd = open("bashful", O_RDONLY);
    if (fd < 0) {
        fprintf(stderr, "open: %s\n", strerror(errno));
        return 1;
    }
    assert(fd >= 0);

    printf("bashful device open\n");

    getchar();

    close(fd);
    printf("bashful device closed\n");

}