#include "utils.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

const char *get_mime_type(const char *path) {
    if (strstr(path, ".html")) return "text/html";
    if (strstr(path, ".css")) return "text/css";
    if (strstr(path, ".js")) return "application/javascript";
    if (strstr(path, ".png")) return "image/png";
    return "text/plain";
}

void send_response(int client_fd, const char *status, const char *type, const char *body) {
    char header[512];
    sprintf(header,
        "HTTP/1.1 %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %lu\r\n\r\n",
        status, type, strlen(body));

    write(client_fd, header, strlen(header));
    write(client_fd, body, strlen(body));
}

void send_file(int client_fd, const char *path) {
    FILE *file = fopen(path, "rb");

    if (!file) {
        send_response(client_fd, "404 Not Found", "text/html", "<h1>404 Not Found</h1>");
        return;
    }

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    char header[512];
    sprintf(header,
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %ld\r\n\r\n",
        get_mime_type(path), size);

    write(client_fd, header, strlen(header));

    char buf[1024];
    while (!feof(file)) {
        int n = fread(buf, 1, sizeof(buf), file);
        write(client_fd, buf, n);
    }

    fclose(file);
}
