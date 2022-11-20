#include "hash-table.h"


hash_solution * hash_table[TABLE_SIZE];
bool initialized = false;

unsigned int hash(uint8_t *hash_value) {
	uint64_t value = 0;
	for (int i=0; i<8; i++){
		value += hash_value[i];
	}
	//printf("The index is: %llu\n", value % TABLE_SIZE);
	return value % TABLE_SIZE;
}

void init_hash_table() {
	for (int i=0; i < TABLE_SIZE; i++) {
		hash_table[i] = NULL;
	}
}

bool hash_table_insert(hash_solution *h) {
	if (h == NULL) return false;
	int index = hash(h->hash_value);
	h->next = hash_table[index];
	hash_table[index] = h;
	return true;
}

hashLookup hash_table_lookup (uint8_t *hash_value) {
	int index = hash(hash_value);
	hash_solution *tmp = hash_table[index];
	while(tmp != NULL && memcmp(tmp->hash_value, hash_value, SHA256_DIGEST_LENGTH) != 0) {
		tmp = tmp->next;
	}

	hashLookup answer;
	answer.exists = 0;

	if(tmp != NULL){
		answer.value = tmp->solution;
		answer.exists = 1;

		//printf("\nThe result is: %lu\n", answer.value);
	}
	return answer;
}

/*
hash_solution *hash_table_lookup (uint8_t *hash_value) {
	int index = hash(hash_value);
	hash_solution *tmp = hash_table[index];
	while(tmp != NULL && memcmp(tmp->hash_value, hash_value, SHA256_DIGEST_LENGTH) != 0) {
		tmp = tmp->next;
	}
	return tmp;
}
*/

void test(uint8_t hashIn[SHA256_DIGEST_LENGTH], uint64_t value){
	if(!initialized){
		init_hash_table();
		initialized = true;
	}

	hash_solution *tmp;
	tmp = (hash_solution *) malloc(sizeof(hash_solution));

	memcpy(tmp->hash_value, hashIn, SHA256_DIGEST_LENGTH);
	tmp->solution = value;

	hash_table_insert(tmp);
	//print_table();
}

void print_table() {
	printf("Start\n");
	for (int i=0; i < TABLE_SIZE; i++) {
		if (hash_table[i] == NULL) {
			printf("\t%i\t---\n",i);
		} else {
			printf("\t%i\t ",i);
			hash_solution *tmp = hash_table[i];
			while (tmp != NULL) {

				/*
				for (int i=0; i<SHA256_DIGEST_LENGTH; i++) {
					printf("%-4u", tmp->hash_value[i]);
				}
				*/
				printf("%lu", tmp->solution);

				printf(" - ");
				tmp = tmp->next;
			}
			printf("\n");
		}
	}
	printf("End\n");
}


/*
int main() {
	
	test((uint8_t []) {'a','b','c','d','A','B','C','D'}, 6);
	test((uint8_t []) {'1','2','3','4','5','6','7','8'}, 1);
	test((uint8_t []) {'D','d','D','d','A','B','C','D'}, 4);


	
	pushTest((uint8_t []) {'a','b','c','d','A','B','C','D'}, 6);
	pushTest((uint8_t []) {'1','2','3','4','5','6','7','8'}, 1);
	pushTest((uint8_t []) {'D','d','D','d','A','B','C','D'}, 4);

	
	//print_table();

	
	init_hash_table();
	print_table();

	hash_solution sol1 = {.hash_value = {'1','2','3','4','5','6','7','8'}, .solution=15};
	hash_solution sol2 = {.hash_value = {'a','b','c','d','e','f','g','i'}, .solution=30};
	hash_solution sol3 = {.hash_value = {'g','b','g','a','a','b','u','o'}, .solution=100};
	hash_solution sol4 = {.hash_value = {'h','h','h','a','b','f','n','m'}, .solution=599};

	hash_solution ole = {.hash_value = {'g','p','g','g','g','g','g','g'}, .solution=34};

	
	hash_table_insert(&sol2);
	hash_table_insert(&sol3);
	hash_table_insert(&sol1);
	printf("hello\n");
	pushSolution2();
	printf("4\n");
	hash_table_insert(&ole);
	hash_table_insert(&sol4);
	print_table();

	
	uint8_t test[SHA256_DIGEST_LENGTH] = {'1','2','3','4','5','6','7','8'};
	hash_solution *tmp = hash_table_lookup(test);
	printf("%llu", tmp->solution);
	
	
	return 0;
}
*/

