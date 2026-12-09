
#ifndef HASH_TABLES_H
#define HASH_TABLES_H

/**
 * struct hash_node_s - a node in the hash table
 * @key: the key
 * @value: the value associated with the key
 * @next: the next node in the same index
 */
typedef struct hash_node_s
{
	char *key;
	char *value;
	struct hash_node_s *next;
} hash_node_t;

/**
 * struct hash_table_s - a hash table
 * @size: size of the array
 * @array: array of hash nodes
 */
typedef struct hash_table_s
{
	unsigned long int size;
	hash_node_t **array;
} hash_table_t;

hash_table_t *hash_table_create(unsigned long int size);
int hash_table_set(hash_table_t *ht, const char *key, const char *value);
unsigned long int hash_djb2(const unsigned char *str);
unsigned long int key_index(const unsigned char *key, unsigned long int size);
char *hash_table_get(const hash_table_t *ht, const char *key);
int update_value(hash_node_t *node, const char *value);
void hash_table_print(const hash_table_t *ht);
void hash_table_delete(hash_table_t *ht);
#endif

