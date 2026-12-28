#include <iostream>
#include <sys/socket.h>
#include <unistd.h>

int main(void)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0)
    {
        std::cerr << "Error creating socket" << std::endl;
        return 1;
    }

    std::cout << "Socket created with file descriptor: " << fd << std::endl;

    close(fd);

    return 0;
}
