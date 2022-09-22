#include "event-handler.h"
#include "priority-queue.h"

uint64_t bruteforce();
int return_to_network();
int send_response();

int network_package_recieved1(char message[PACKET_REQUEST_SIZE]) {
    
    uint8_t hash[32];
    memcpy(hash, (message+PACKET_REQUEST_HASH_OFFSET), SHA256_DIGEST_LENGTH);

    uint64_t start;
    memcpy(&start, (message+PACKET_REQUEST_START_OFFSET), sizeof(uint64_t));
    start = be64toh(start);
    
    uint64_t end;
    memcpy(&end, (message+PACKET_REQUEST_END_OFFSET), sizeof(uint64_t));
    end = be64toh(end);
    
    // make sure everything works if there are multiple things in the priority queue
    insert(hash, start, end, 5);
    struct node *node = NULL;
    getFirstElement(&node);
    if (node == NULL)
        printf("Node is NULL.\n");
    else {
        uint64_t answer = bruteforce((*node).hash, (*node).start, (*node).end);
        // printf("Freeing node.\n");
        // printf("node: %p\n", node);
        // printf("(*node).start: %lu\n", (*node).start);
        free(node);
        // printf("Node freed.\n");
        // printf("node: %p\n", node);
        // printf("(*node).start: %lu\n", (*node).start); // why can this still be accessed? Shouldn't it have been freed?

        return_to_network(answer);
    }
    return 1;
}

int return_to_network(uint64_t answer) {
    send_response(answer);
}