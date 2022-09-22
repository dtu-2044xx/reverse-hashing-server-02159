#include <stdint.h>

int initialize_network();
void *listen1(void *vargp);
void send_response(uint64_t answer, int socket);