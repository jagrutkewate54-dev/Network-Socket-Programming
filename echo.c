#include <arpa/inet.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void check(int result) {
    if (result < 0) { perror("socket operation"); exit(1); }
}

static void send_all(int fd, const char *p, size_t left) {
    while (left) {
        ssize_t n = send(fd, p, left, MSG_NOSIGNAL);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) { perror("send"); exit(1); }
        left -= n;
        p += n;
    }
}

int main(int argc, char **argv) {
    if (argc != 2) { fprintf(stderr, "Usage: ./echo server | ./echo MESSAGE\n"); return 2; }
    int server = strcmp(argv[1], "server") == 0;
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    check(fd);
    struct sockaddr_in addr = {.sin_family = AF_INET, .sin_port = htons(5050),
                               .sin_addr.s_addr = htonl(INADDR_LOOPBACK)};
    if (server) {
        int yes = 1;
        check(setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes));
        check(bind(fd, (struct sockaddr *)&addr, sizeof addr));
        check(listen(fd, 1));
        puts("Ready"); fflush(stdout);
        int peer = accept(fd, NULL, NULL);
        check(peer);
        close(fd);
        fd = peer;
    } else {
        check(connect(fd, (struct sockaddr *)&addr, sizeof addr));
        send_all(fd, argv[1], strlen(argv[1]));
        check(shutdown(fd, SHUT_WR));
    }
    char buf[512];
    for (;;) {
        ssize_t n = recv(fd, buf, sizeof buf, 0);
        if (n < 0 && errno == EINTR) continue;
        check((int)n);
        if (!n) break;
        if (server) send_all(fd, buf, n);
        else fwrite(buf, 1, n, stdout);
    }
    close(fd);
    if (!server) putchar('\n');
    return 0;
}
