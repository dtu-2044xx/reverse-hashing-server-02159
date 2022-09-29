#include <stdint.h>
#include "messages.h"

struct request_parameters {
    uint8_t hash[32];
    uint64_t start;
    uint64_t end;
    uint8_t priority;
    uint8_t port;
};

struct request_parameters parse_request();