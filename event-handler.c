#include "event-handler.h"


uint64_t bruteforce();
int return_to_network();
int send_response();
char * MESSAGE;
pthread_mutex_t message_revieved_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t message_recieved_cond = PTHREAD_COND_INITIALIZER;
int message_initialized =0;

 
void *event_handle(void * ptr){
    while(1){
    
        pthread_mutex_lock(&message_revieved_lock);
        while(message_initialized==0){
            pthread_cond_wait(&message_recieved_cond,&message_revieved_lock);
        }
    
        
        network_package_recieved1(MESSAGE);
        message_initialized=0;
        
    }
}

int gotMessage(char message[PACKET_REQUEST_SIZE]){
    
    pthread_mutex_lock(&message_revieved_lock);
   
    MESSAGE=message;

    message_initialized=1;

    pthread_cond_signal(&message_recieved_cond);
        
    pthread_mutex_unlock(&message_revieved_lock);
}

int network_package_recieved1(char message[PACKET_REQUEST_SIZE]) {
    
    uint8_t hash[32];
    memcpy(hash, (message+PACKET_REQUEST_HASH_OFFSET), SHA256_DIGEST_LENGTH);

    uint64_t start;
    memcpy(&start, (message+PACKET_REQUEST_START_OFFSET), sizeof(uint64_t));
    start = be64toh(start);
    
    uint64_t end;
    memcpy(&end, (message+PACKET_REQUEST_END_OFFSET), sizeof(uint64_t));
    end = be64toh(end);
    pthread_mutex_unlock(&message_revieved_lock);
    uint64_t answer = bruteforce(hash, start, end);
    return_to_network(answer);

    return 0;
}

int return_to_network(uint64_t answer) {
    send_response(answer);
}