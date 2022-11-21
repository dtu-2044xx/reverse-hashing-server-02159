#include "hash-table.h"


hash_solution * hash_table[TABLE_SIZE];
bool initialized = false;

// Hashes the input into an index of the Hash Table array
unsigned int hash(uint8_t *hash_value) {
	uint64_t value = 0;
	for (int i=0; i<8; i++){
		value += hash_value[i];
	}
	//printf("The index is: %llu\n", value % TABLE_SIZE);
	return value % TABLE_SIZE;
}

// Initialize the Hash Table with NULL values
void init_hash_table() {
	for (int i=0; i < TABLE_SIZE; i++) {
		hash_table[i] = NULL;
	}
}

// Inserts a hash_solution struct into the Hash Table
bool hash_table_insert(hash_solution *h) {
	if (h == NULL) return false;
	int index = hash(h->hash_value);
	h->next = hash_table[index];
	hash_table[index] = h;
	return true;
}

// Seaches the Hash Table for the given input and returns a struct with a bool and the solution to the hash if found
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

// The received hash and solution is put into a hash_solution struct and then put into the Hash Table
void pushToHashTable(uint8_t hashIn[SHA256_DIGEST_LENGTH], uint64_t value){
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

// Prints the Hash Table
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

