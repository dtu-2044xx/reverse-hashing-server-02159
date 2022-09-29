#include <stdint.h>

int initialize_network(void* port);
void *listen1(void* port);
void send_response(uint64_t answer, int socket);