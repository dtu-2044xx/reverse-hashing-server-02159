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

struct lookupResult lookup(uint8_t hashIn[]) {
	struct solutionList *p;
	p = solutionHead;

	struct lookupResult answer;
	answer.exists = 0;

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

	printf("\nThe answer is %llu", lookup((uint8_t []) {1, 2, 9, 4}).value);	

	printf("\n");
	return 0;

}
*/
