#ifndef SOLUTIONS
#define SOLUTIONS

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <openssl/sha.h>

/*
struct solutionLists {
	uint8_t hash[SHA256_DIGEST_LENGTH];
	uint64_t data;
	struct solutionList *next;
};
*/
struct lookupResult {
	uint64_t value;
	uint8_t exists;
};

struct solutionList {
	uint8_t hash[SHA256_DIGEST_LENGTH];
	uint64_t data;
	struct solutionList *next;
};

struct solutionList *solutionHead;
void pushSolution(uint8_t hashIn[], uint64_t value);
struct answerExists exists(uint8_t hashIn[]);
struct lookupResult lookup(uint8_t hashIn[]); 
#endif