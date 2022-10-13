#ifndef EVENTHANDLER
#define EVENTHANDLER

#include "messages.h"

int return_to_network(uint64_t answer,int socket);
void *event_handle(void *ptr);
int gotMessage(char message[PACKET_REQUEST_SIZE],int socket);
int network_package_recieved1(char message[PACKET_REQUEST_SIZE],int socket); 
#endif