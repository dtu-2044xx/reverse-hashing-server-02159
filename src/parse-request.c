#include <string.h>

#include "parse-request.h"

struct request_parameters parse_request(char request[PACKET_REQUEST_SIZE], int socket) {

    struct request_parameters req;

    memcpy(req.hash, (request+PACKET_REQUEST_HASH_OFFSET), SHA256_DIGEST_LENGTH); // Copies from where the hash begins in the 49 byte message to where it ends, over to the req's hash variable.

    memcpy(&req.start, (request+PACKET_REQUEST_START_OFFSET), sizeof(uint64_t));
    req.start = be64toh(req.start); // Converts the given big endian integer to this computer's byte order.
        
    memcpy(&req.end, (request+PACKET_REQUEST_END_OFFSET), sizeof(uint64_t));
    req.end = be64toh(req.end);

    memcpy(&req.priority, (request+PACKET_REQUEST_PRIO_OFFSET), sizeof(uint8_t));
    req.port=socket;

    return req;
}