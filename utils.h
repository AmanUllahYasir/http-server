#ifndef UTILS_H
#define UTILS_H

void send_file(int client_fd, const char *path);
void send_response(int client_fd, const char *status, const char *type, const char *body);
const char *get_mime_type(const char *path);

#endif
