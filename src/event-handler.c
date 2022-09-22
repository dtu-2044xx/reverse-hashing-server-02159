#include <pthread.h>

#include "event-handler.h"
#include "bruteforce.h"
#include "parse-request.h"
#include "tcp-connection.h"

char * MESSAGE;
pthread_mutex_t message_revieved_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t message_recieved_cond = PTHREAD_COND_INITIALIZER;
int message_initialized =0;

int return_to_network(uint64_t answer) {
    send_response(answer);
}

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
    
      pthread_mutex_unlock(&message_revieved_lock);

    struct request_parameters req = parse_request(message);
    uint64_t answer = bruteforce(req.hash, req.start, req.end);
    return_to_network(answer);

    return 0;
}
