# Memory Maps Analysis

## Introduction

This document analyzes how the programs in this project use memory during execution.

The analysis focuses on:

- **Stack:** Local variables and function call frames.
- **Heap:** Dynamically allocated memory using `malloc`.
- **Pointers:** Memory addresses and pointer relationships.
- **Memory lifetime:** When memory is allocated, used, and released.

## Program 1: stack_example

### 1. Program Overview

This program demonstrates stack memory and recursion through the `walk_stack()` and `dump_frame()` functions.

The `walk_stack()` function calls itself until the depth reaches 3. Each recursive call creates its own stack frame with independent local variables.

### 2. Execution Steps

1. `main()` calls `walk_stack(0, 3)`.
2. `walk_stack()` creates `marker = 0` and calls `dump_frame("enter", 0)`.
3. The function recursively calls itself with depths 1, 2, and 3.
4. Each call creates a separate `marker` variable.
5. At depth 3, recursion stops because `depth < max_depth` is false.
6. The functions return in reverse order: depth 3, 2, 1, then 0.
7. Each returning call executes `dump_frame("exit", depth)` before its stack frame ends.

### 3. Stack Memory

Each `walk_stack()` call has its own stack frame containing:
- `depth`
- `max_depth`
- `marker`

At depth 3, four independent `marker` variables exist:

| Depth | marker value | Observed address |
|---|---:|---|
| 0 | 0 | 0x7ffc637474c4 |
| 1 | 10 | 0x7ffc63747494 |
| 2 | 20 | 0x7ffc63747464 |
| 3 | 30 | 0x7ffc63747434 |

The `dump_frame()` function also creates local variables:
- `local_int`
- `local_buf`
- `p_local`

These variables exist only during each `dump_frame()` call. Its stack frame is released when the function returns.

### 4. Heap Memory

This program does not use `malloc()`, `calloc()`, or `free()`.

No dynamic heap allocation is performed explicitly in the program.

### 5. Pointer Relationships

The statement `int *p_local = &local_int;` stores the address of `local_int` in `p_local`.

The execution output confirms this relationship because `&local_int` and `p_local` have the same address.

`local_buf` occupies a separate memory location and is not dynamically allocated.

### 6. Memory Lifetime

- Each `walk_stack()` frame exists from function entry until that particular call returns.
- Each `marker` variable has the lifetime of its corresponding `walk_stack()` call.
- The local variables in `dump_frame()` exist only while that function executes.
- When recursion returns, the corresponding stack frame ends.
- No heap memory needs to be released because the program performs no explicit dynamic allocation.

### Observed Behavior

The output shows four recursive calls entering at depths 0 through 3, followed by four returns in reverse order.

The observed addresses decrease as recursion becomes deeper. This is consistent with downward stack growth in this execution environment, but it is not guaranteed by the C language.
## Program 2: heap_example

### 1. Program Overview

This program demonstrates dynamic memory allocation using malloc() and memory leaks.

The Person structure contains a pointer to a separately allocated name and an integer age.

### 2. Execution Steps

1. main() initializes alice and bob to NULL.
2. person_new() allocates memory for a Person structure.
3. It allocates another memory block for the person's name.
4. It copies the name into the allocated memory and assigns the age.
5. The function returns the Person pointer.
6. main() creates Alice and Bob.
7. Bob's name and structure are both freed.
8. Alice's structure is freed, but her name allocation is not released.

### 3. Stack Memory

The main() function has two local pointer variables:

- alice
- bob

These pointer variables are local to main(). They store addresses of dynamically allocated Person structures.

The person_new() function also has local variables:

- i
- len
- p

These variables exist only during the function call.

### 4. Heap Memory

Four allocations occur when both people are created successfully:

| Allocation | Observed address | Contents |
|---|---|---|
| Alice structure | 0x561a8804c6b0 | age = 30, name pointer |
| Alice name | 0x561a8804c6d0 | Alice string |
| Bob structure | 0x561a8804c6f0 | age = 41, name pointer |
| Bob name | 0x561a8804c710 | Bob string |

The addresses are from one execution and may change in another run.

### 5. Pointer Relationships

- alice points to Alice's Person structure.
- alice->name points to Alice's separately allocated name.
- bob points to Bob's Person structure.
- bob->name points to Bob's separately allocated name.

Each Person structure and its name are separate heap allocations.

### 6. Memory Lifetime

- Bob's name is released by free(bob->name).
- Bob's structure is released by free(bob).
- Alice's structure is released by person_free_partial(alice).
- Alice's name is not released and remains allocated.

This causes a memory leak because the program loses the pointer needed to release Alice's name.

### AI Explanation Review

**Misleading explanation:** Freeing a Person structure also frees the memory used by its name.

**Correction:** free(p) releases only the allocation addressed by p. It does not automatically release memory allocated separately for p->name. The name must be freed separately before freeing the structure.

### Why the Correction Matters

Every successful malloc allocation must have its own matching free. Releasing a structure does not automatically release other heap allocations referenced by its pointer fields.

## Program 3: aliasing_example

### 1. Program Overview

This program demonstrates pointer aliasing and use-after-free.

The make_numbers() function allocates an array of five integers and returns its address.

### 2. Execution Steps

1. main() initializes a and b to NULL and sets n to 5.
2. make_numbers(5) allocates memory for five integers.
3. The array is initialized with 0, 11, 22, 33, and 44.
4. The returned address is assigned to a.
5. b = a copies the address, so both pointers refer to the same allocation.
6. free(a) releases the allocated array.
7. The program then reads b[2] and writes b[3] after the allocation has been freed.

### 3. Stack Memory

main() has three local variables:

- a: pointer to the allocated array.
- b: pointer that receives the same address as a.
- n: integer with value 5.

make_numbers() has its own local variables:

- i: loop counter.
- arr: pointer to the allocated array.
- n: function parameter.

The make_numbers() stack frame ends when the function returns. The allocated array remains in the heap until it is freed.

### 4. Heap Memory

One allocation is made:

- Size: 5 * sizeof(int), enough for five integers.
- Observed address: 0x55f711cd86b0.
- Values before free: 0, 11, 22, 33, 44.

The observed address may change in another execution.

### 5. Pointer Relationships

Before free(a), both a and b contain the same observed address:

0x55f711cd86b0

Therefore, a and b are aliases. They refer to one array, not two separate arrays.

### 6. Memory Lifetime

- The array is allocated inside make_numbers().
- It remains allocated after make_numbers() returns.
- free(a) releases the array.
- b does not become a valid pointer just because its stored address still appears in the output.
- Reading b[2] and writing b[3] after free are both undefined behavior.

The observed value 1512031205 is not reliable array data. It is an unpredictable result of accessing memory after its lifetime has ended.

### AI Explanation Review

**Misleading explanation:** Assigning b = a creates a second copy of the array.

**Correction:** The assignment copies only the pointer value (the address). Both pointers refer to the same heap allocation. No second array is created.

After free(a), the allocation is released. Accessing the array through b is still invalid.

### Why the Correction Matters

Pointer assignment does not duplicate the object. Understanding aliases helps prevent accidental use-after-free and other memory errors.

---

## Program 4: crash_example

### 1. Program Overview

This program demonstrates a NULL pointer dereference.

The allocate_numbers() function returns NULL when the requested number of elements is zero or negative.

### 2. Execution Steps

1. main() initializes nums to NULL and n to 0.
2. main() calls allocate_numbers(0).
3. The function checks whether n is less than or equal to zero.
4. Because n is zero, the function returns NULL without calling malloc().
5. nums receives the returned NULL pointer.
6. The statement nums[0] = 42 attempts to write through a NULL pointer.
7. The program terminates with a segmentation fault in this execution.

### 3. Stack Memory

main() has two local variables:

- nums: pointer initialized to NULL.
- n: integer with value 0.

allocate_numbers() has its own local variables:

- arr: pointer initialized to NULL.
- i: loop counter.
- n: function parameter.

The allocate_numbers() stack frame ends when the function returns.

### 4. Heap Memory

No heap allocation occurs.

The function returns before reaching malloc(), because n <= 0 is true.

### 5. Pointer Relationships

- nums is assigned the NULL pointer returned by allocate_numbers().
- nums does not point to an allocated array.
- nums[0] attempts to dereference NULL, which is invalid.

### 6. Memory Lifetime

- nums and n are local variables in main() and remain within main() until it terminates.
- arr and i are local variables in allocate_numbers() and cease to exist when that function returns.
- No heap allocation is created, so there is no allocated block to free.
- The program crashes before reaching the later printf() and free(nums) statements.

### AI Explanation Review

**Misleading explanation:** The program allocates an array of zero elements and then accesses its first element.

**Correction:** allocate_numbers() returns NULL before calling malloc(). No array is allocated. The crash is caused by dereferencing the NULL pointer, not by accessing an element of an allocated zero-length array.

### Why the Correction Matters

A NULL pointer is not a valid address for accessing an object. Always check allocation results and function return values before dereferencing pointers.
## Conclusion

These programs demonstrate the differences between Stack and Heap memory.

- **Stack:** Stores local variables and function call frames. Recursive calls create separate stack frames, and each frame ends when its function returns.
- **Heap:** Stores dynamically allocated memory using malloc(). Allocated memory remains available until it is released using free().
- **Pointers:** Store memory addresses. Assigning one pointer to another copies the address, so both pointers can refer to the same allocation.
- **Memory lifetime:** A pointer may become dangling after its memory is freed. Accessing freed memory or dereferencing NULL causes undefined behavior.

Reviewing the AI explanations helped identify misleading descriptions and replace them with accurate explanations based on the actual program behavior.

Memory ownership:
The main function receives the pointers alice and bob from person_new().
Each Person structure and each name is allocated separately.
Therefore, each allocation must be freed separately.
For Bob, both the name and the structure are freed.
For Alice, only the structure is freed, so the name allocation remains
unfreed and causes a memory leak.
