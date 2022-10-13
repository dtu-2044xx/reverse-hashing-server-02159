#ifndef PARSING
#define PARSING

#include <stdint.h>
#include "messages.h"
#include "priority-queue.h"

struct node parse_request(char request[PACKET_REQUEST_SIZE]);
#endif