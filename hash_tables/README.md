## 0. Create a hash table

Function: `hash_table_create`

- Creates a new hash table.
- Allocates memory for the hash table structure.
- Allocates an array of hash node pointers.
- Initializes all array elements to NULL.
- Returns NULL if the size is 0 or memory allocation fails.

## 0. Create a hash table

Function: `hash_table_create`

- Creates a hash table with a specified size.
- Allocates memory for the hash table and its array.
- Initializes all array elements to NULL.
- Returns NULL if the size is 0 or allocation fails.

## 1. djb2

Function: `hash_djb2`

- Implements the djb2 hashing algorithm.
- Starts with a hash value of 5381.
- Processes each character using hash * 33 + character.
- Returns the calculated hash value.

## 2. Key to index

Function: `key_index`

- Uses the djb2 hash function to hash a key.
- Calculates the index using the hash value modulo the array size.
- Returns the index where the key/value pair should be stored.
