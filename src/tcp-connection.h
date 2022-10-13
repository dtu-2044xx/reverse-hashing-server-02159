#ifndef TCPCONNECT
#define TCPCONNECT

#include <stdint.h>

int initialize_network(void* port);
void *listener(void* port);
void send_response(uint64_t answer, int socket);
#endif