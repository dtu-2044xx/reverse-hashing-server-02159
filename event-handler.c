#include "event-handler.h"
#include "parse-request.h"

uint64_t bruteforce();
int return_to_network();
int send_response();

int network_package_recieved1(char message[PACKET_REQUEST_SIZE]) {
    
    struct request_parameters req = parse_request(message);
    uint64_t answer = bruteforce(req.hash, req.start, req.end);
    return_to_network(answer);
    return 1;
}

int return_to_network(uint64_t answer) {
    send_response(answer);
}