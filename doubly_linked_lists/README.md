## 1. List length

Function: `dlistint_len`

- Counts the number of nodes in a doubly linked list.
- Traverses the list from head to tail.
- Returns the total number of nodes.
- Returns 0 if the list is empty.
## 2. Add node

Function: `add_dnodeint`

- Adds a new node at the beginning of the list.
- Updates the previous and next pointers.
- Returns the new node address, or NULL if allocation fails.

## 3. Add node at the end

Function: `add_dnodeint_end`

- Adds a new node at the end of the list.
- Connects the new node to the previous tail.
- Sets the new node's next pointer to NULL.
- Returns the new node address, or NULL if allocation fails.

## 4. Free list

Function: `free_dlistint`

- Frees every node in a doubly linked list.
- Saves the next node before freeing the current node.
- Handles an empty list safely.

## 5. Get node at index

Function: `get_dnodeint_at_index`

- Returns the node at the requested index.
- Index starts from 0.
- Returns NULL if the node does not exist.

## 6. Sum list

Function: `sum_dlistint`

- Returns the sum of all node values.
- Returns 0 if the list is empty.

## 7. Insert at index

Function: `insert_dnodeint_at_index`

- Inserts a new node at a specified index.
- Updates the previous and next pointers.
- Returns NULL if insertion is not possible.

## 8. Delete at index

Function: `delete_dnodeint_at_index`

- Deletes a node at a specified index.
- Updates the previous and next pointers.
- Returns 1 on success and -1 on failure.
