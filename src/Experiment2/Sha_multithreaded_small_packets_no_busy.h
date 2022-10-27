#ifndef SHAMULTITHREADEDPACKETSNOBUSY
#define SHAMULTITHREADEDPACKETSNOBUSY

#include <stdint.h>

void solveSHAMultithreadedSmallPackets();
void *brutethread();
void initialize_threads();
void makeworkers();
void solveSHA();
#endif