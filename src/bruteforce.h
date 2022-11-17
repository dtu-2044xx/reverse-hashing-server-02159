#ifndef BRUTEFORCE
#define BRUTEFORCE

#include <stdint.h>
#include "messages.h"

#if (EXPERIMENT == 4 || EXPERIMENT == 6)
uint64_t* bruteforce(uint8_t recvHash[], uint64_t start, uint64_t end, uint64_t* req_answer, pthread_mutex_t* req_answer_mutex);
#elif (EXPERIMENT == 5 || EXPERIMENT == 7)
void* bruteforce();
#else
int bruteforce();
#endif
#endif