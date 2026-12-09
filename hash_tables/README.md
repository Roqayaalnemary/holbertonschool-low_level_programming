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

## 3. Add an element to the hash table

Function: `hash_table_set`

- Adds a new key/value pair to the hash table.
- Updates the value if the key already exists.
- Uses `strdup` to duplicate the key and value.
- Handles collisions using linked lists.
- Inserts new nodes at the beginning of the list.
- Returns 1 on success and 0 on failure.

## 4. Retrieve a value

Function: `hash_table_get`

- Retrieves the value associated with a given key.
- Uses key_index to locate the correct array index.
- Searches the linked list at that index.
- Returns the value if the key is found.
- Returns NULL if the key does not exist.

## 5. Print a hash table

Function: `hash_table_print`

- Prints all key/value pairs in the hash table.
- Traverses the array in order.
- Traverses each linked list in order.
- Prints the pairs using the required format.
- Prints nothing if the hash table is NULL.

## 6. Delete a hash table

Function: `hash_table_delete`

- Deletes all nodes in the hash table.
- Frees each node's key and value.
- Frees the hash table array.
- Frees the hash table structure.
- Does nothing if the hash table is NULL.
