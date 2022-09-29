#include <stdio.h>
#include <stdlib.h>

struct solutionList {
	int data;
	struct solutionList *next;
};

struct solutionList *solutionHead;

//void pushSolution();
//void exist();
//void printSolutions();

void pushSolution(int value) {
	struct solutionList *p;
	p = (struct solutionList *) malloc(sizeof(struct solutionList *));
	p->data = value;
	p->next = solutionHead;
	solutionHead = p;
}

void print() {
    struct solutionList *p;
    p = solutionHead;
    if(p == NULL) {
        printf("\nNothing to print");
    }
    else {
        printf("\nPrinting values\n");
        while (p != NULL) {
            printf("\n%d", p->data);
            p = p->next;
        }
    }
 }

void exist(int value) {
	struct solutionList *p;
	p = solutionHead;

	if (p == NULL) {
		printf("\nNo solutions stored");
	}
	else {
		while (p != NULL) {
			if (p->data == value) { 
				printf("\njubi");
				break;
			}
			p = p->next;
		}
	}
}

int main() {
	pushSolution(6);
	pushSolution(5);
	pushSolution(1);
	pushSolution(8);
	pushSolution(2);
	pushSolution(7);
	pushSolution(1);
	pushSolution(4);
	pushSolution(0);
	pushSolution(8);

	print();

	exist(8);	
	pushSolution(0);
	pushSolution(0);
	pushSolution(0);

	print();
	//exist(7);
}

