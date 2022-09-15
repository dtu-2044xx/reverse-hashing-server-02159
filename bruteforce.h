#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <openssl/sha.h>

uint64_t bruteforce(uint8_t recvHash[], uint64_t start, uint64_t end);