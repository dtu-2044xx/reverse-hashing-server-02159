/*
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

const int SHA256_DIGEST_LENGTH = 4;
struct solutionList {
	uint8_t hash[SHA256_DIGEST_LENGTH];
	uint64_t data;
	struct solutionList *next;
};

struct answerExists {
	uint64_t value;
	uint8_t exists;
};


struct solutionList *solutionHead;

//void pushSolution();
//void exist();
//void printSolutions();
*/

#include "solutions.h"

struct solutionList {
	uint8_t hash[SHA256_DIGEST_LENGTH];
	uint64_t data;
	struct solutionList *next;
};

void pushSolution(uint8_t hashIn[], uint64_t value) {
	struct solutionList *p;
	p = (struct solutionList *) malloc(sizeof(struct solutionList));
	
	memcpy(p->hash, hashIn, SHA256_DIGEST_LENGTH);
	p->data = value;
	p->next = solutionHead;
	solutionHead = p;
}

/*
void print() {
    struct solutionList *p;
    p = solutionHead;
    if(p == NULL) {
        printf("\nNothing to print");
    }
    else {
        printf("\nPrinting values\n");
        while (p != NULL) {
            printf("\n%llu", p->data);
            p = p->next;
        }
    }
 }
*/

struct answerExists exist(uint8_t hashIn[]) {
	struct solutionList *p;
	p = solutionHead;

	struct answerExists answer;
	answer.exists = -1;

	while(p != NULL) {
		if(memcmp(p->hash, hashIn, SHA256_DIGEST_LENGTH) == 0) {
			//printf("\nThe answer is: %llu", p->data);
			answer.value = p->data;
			answer.exists = 1;
			return answer;
			break;
		}
		p = p->next;
	}
	
	return answer;

}

/*
int main() {
	pushSolution((uint8_t []) {1, 2, 3, 4}, 6);
	pushSolution((uint8_t []) {1, 2, 3, 4}, 5);
	pushSolution((uint8_t []) {1, 2, 3, 4}, 1);
	pushSolution((uint8_t []) {1, 2, 3, 4}, 8);
	pushSolution((uint8_t []) {1, 2, 3, 4}, 2);
	pushSolution((uint8_t []) {1, 2, 3, 4}, 7);
	pushSolution((uint8_t []) {1, 2, 3, 4}, 1);
	pushSolution((uint8_t []) {1, 2, 9, 4}, 4);
	pushSolution((uint8_t []) {1, 2, 3, 4}, 0);
	pushSolution((uint8_t []) {1, 2, 3, 4}, 8);

	print();

	printf("\nThe answer is %llu", exist((uint8_t []) {1, 2, 9, 4}).value);	

	printf("\n");
	return 0;

}
*/
