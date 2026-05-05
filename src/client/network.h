#ifndef NETWORK_H
#define NETWORK_H

#define SEND_BUFFER 1024
#define RECV_BUFFER 2048

void send_command(int sc, const char* cmd);

int recv_response(int sc, char* buffer);

#endif