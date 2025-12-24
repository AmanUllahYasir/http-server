#include "http.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define BUFFER 8192

void handle_http_request(int client_fd) {
    char buffer[BUFFER];
    read(client_fd, buffer, BUFFER);

    char method[8], path[256];
    sscanf(buffer, "%s %s", method, path);

    if (strcmp(method, "GET") != 0) {
        send_response(client_fd, "405 Method Not Allowed", "text/plain", "Method Not Allowed");
        return;
    }

    if (strcmp(path, "/") == 0)
        strcpy(path, "/index.html");

    char full_path[512] = "www";
    strcat(full_path, path);

    send_file(client_fd, full_path);
}
