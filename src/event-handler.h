#ifndef EVENTHANDLER
#define EVENTHANDLER

#include "messages.h"
#include <semaphore.h>
#include <pthread.h>

pthread_mutex_t queue;
void *event_handle(void *ptr);
int gotMessage(char message[PACKET_REQUEST_SIZE],int socket);
#endif