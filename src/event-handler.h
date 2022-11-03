#ifndef EVENTHANDLER
#define EVENTHANDLER

#include "messages.h"
#include <pthread.h>
#include "priority-queue.h"
#include "parse-request.h"
#include "tcp-connection.h"
#include "messages.h"
#include "solutions.h"
#include "solve.h"

int return_to_network(uint64_t answer,int socket);
int gotMessage(char message[PACKET_REQUEST_SIZE],int socket);
#endif