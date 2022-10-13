#ifndef PARSING
#define PARSING

#include <stdint.h>
#include "messages.h"

struct request_parameters {
    uint8_t hash[32];
    uint64_t start;
    uint64_t end;
    uint8_t priority;
};

struct request_parameters parse_request(char request[PACKET_REQUEST_SIZE]);
#endif