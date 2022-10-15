#ifndef EVENTHANDLER
#define EVENTHANDLER

#include "messages.h"

void *event_handle(void *ptr);
int gotMessage(char message[PACKET_REQUEST_SIZE],int socket);
#endif