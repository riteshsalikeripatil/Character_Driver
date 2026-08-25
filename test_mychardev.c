#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define DEVICE "/dev/mychardev"
#define BUFFER_SIZE 1024

int main(void)
{
    int fd;
    char buffer[BUFFER_SIZE];
    const char *message = "Hello from userspace!";

    fd = open(DEVICE, O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    if (write(fd, message, strlen(message)) < 0) {
        perror("write");
        close(fd);
        return 1;
    }

    memset(buffer, 0, sizeof(buffer));

    if (read(fd, buffer, sizeof(buffer) - 1) < 0) {
        perror("read");
        close(fd);
        return 1;
    }

    printf("Driver returned: %s\n", buffer);

    close(fd);
    return 0;
}
