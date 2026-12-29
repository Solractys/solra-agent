#include <iostream>
#include <ostream>
#include <sstream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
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

    struct sockaddr_in addr = {};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9931);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if ((connect(fd, (struct sockaddr *)&addr, sizeof(addr))) < 0)
    {
        std::cerr << "Error connecting to server" << std::endl;
        close (fd);
        return 1;
    }
    std::string body =
        "{"
        "\"model\": \"ggml-org/Qwen3.5-0.8B-GGUF:Q8_0\","
        "\"messages\": ["
            "{"
                "\"role\": \"user\","
                "\"content\": \"O que e um ponteiro em C?\""
            "}"
        "],"
        "\"max_tokens\": 580,"
        "\"stream\": false"
        "}"
    ;
    std::ostringstream oss;
        oss << "POST /v1/chat/completions HTTP/1.1\r\n" <<
        "Host: localhost:9931\r\n" <<
        "Content-Type: application/json\r\n" <<
        "Content-Length: " << body.size() << "\r\n" <<
        "Connection: close\r\n" <<
        "\r\n" <<
        body;

    std::string req = oss.str();
    size_t sent = 0;

    while (sent < req.size())
    {
       ssize_t n = send(fd, req.c_str() + sent, req.size() - sent, 0);
       if (n <= 0)
       {
           close (fd);
           return (1);
       }
       sent += n;
    }

    char buffer[1024];
    ssize_t n;
    while ((n = recv(fd, buffer, sizeof(buffer) - 1, 0)) > 0)
    {
        buffer[n] = '\0';
        std::cout << buffer << std::endl;
    }

    if (n < 0)
    {
        std::cerr << "Error receiving data from server" << std::endl;
    }

    close(fd);
    return n < 0 ? 1 : 0;
}
