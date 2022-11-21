//#ifndef SOLUTIONS
//#define SOLUTIONS
#define TABLE_SIZE 100
//#define SHA256_DIGEST_LENGTH 8

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <openssl/sha.h>

typedef struct hashLookup {
	uint64_t value;
	uint8_t exists;
} hashLookup;

typedef struct hash_solution{
	uint8_t hash_value[SHA256_DIGEST_LENGTH];
	uint64_t solution;
	struct hash_solution *next;
} hash_solution;

unsigned int hash();
void init_hash_table();
bool hash_table_insert();
hashLookup hash_table_lookup();
//hash_solution *hash_table_lookup();
void print_table();
void pushToHashTable();
