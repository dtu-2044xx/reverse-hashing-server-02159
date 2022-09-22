#include "messages.h"

void *event_handle(void *ptr,int socket);
int gotMessage(char message[PACKET_REQUEST_SIZE],int socket);
int network_package_recieved1(char message[PACKET_REQUEST_SIZE],int socket); 