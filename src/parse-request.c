#include <string.h>

#include "parse-request.h"

struct node parse_request(char request[PACKET_REQUEST_SIZE]) {

    struct node req;

    memcpy(req.hash, (request+PACKET_REQUEST_HASH_OFFSET), SHA256_DIGEST_LENGTH); // Copies from where the hash begins in the 49 byte message to where it ends, over to the req's hash variable.

    memcpy(&req.start, (request+PACKET_REQUEST_START_OFFSET), sizeof(uint64_t));
    req.start = be64toh(req.start); // Converts the given big endian integer to this computer's byte order.
        
    memcpy(&req.end, (request+PACKET_REQUEST_END_OFFSET), sizeof(uint64_t));
    req.end = be64toh(req.end);

    #if(TEST)
        printf("Start %ld, End %ld\n", req.start, req.end);
    #endif

    uint8_t priority;
    memcpy(&priority, (request+PACKET_REQUEST_PRIO_OFFSET), sizeof(uint8_t));
    req.urgency = req.start <= req.end ? (req.end - (req.start - 1)) / (priority + 1) : (req.start - (req.end - 1)) / (priority + 1); // the smaller the priority, the more important it is to solve the request fast. Adding one to priority in case it is zero

    return req;
}