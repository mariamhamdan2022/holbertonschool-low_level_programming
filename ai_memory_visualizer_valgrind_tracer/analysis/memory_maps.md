# AI Memory Visualizer - Memory Maps

## 1. Stack Example: Recursion and Stack Frames

The program calls `walk_stack(0, 3)`. Each recursive call creates a separate stack frame.

### Stack frame contents

Each `walk_stack` frame contains:
- `depth`: function parameter.
- `max_depth`: function parameter.
- `marker`: local integer.

Each call to `dump_frame` creates another temporary frame containing:
- `local_int`: local integer.
- `local_buf`: local character array of 16 bytes.
- `p_local`: pointer to `local_int`.

### Observed values

| depth | marker | local_int | local_buf[0] |
|---:|---:|---:|---|
| 0 | 0 | 100 | A |
| 1 | 10 | 101 | B |
| 2 | 20 | 102 | C |
| 3 | 30 | 103 | D |

The output confirms that `p_local` has the same address as `local_int` in each `dump_frame` call.

When recursion reaches depth 3, calls return in reverse order: 3, 2, 1, 0.

Local variables cease to exist when their function returns. No heap allocation occurs in this program.

The printed addresses are runtime examples and may change between executions.

## 2. Heap Example: Allocations and Memory Leak

The `Person` structure contains a `char *name` pointer and an integer `age`.

The `person_new` function performs two separate heap allocations:

1. `malloc(sizeof(Person))` allocates the Person structure.
2. `malloc(len + 1)` allocates a character array for the copied name and its null terminator.

The local pointers `alice` and `bob` are in the stack frame of `main`. The Person structures and their name arrays are on the heap.

### Memory cleanup

For Bob:
- `free(bob->name)` releases the name array.
- `free(bob)` releases the Person structure.

For Alice:
- `person_free_partial(alice)` releases only the Person structure.
- It does not release `alice->name`.

Therefore, Alice's name allocation remains allocated but unreachable. This is a memory leak.

Correct cleanup for Alice would be:

    free(alice->name);
    free(alice);

The string literals "Alice" and "Bob" have static storage duration. Their copied character arrays are dynamically allocated on the heap.

## 3. Aliasing Example: Shared Heap Memory and Use-After-Free

The function `make_numbers(5)` allocates an array of five integers on the heap.

The array values are:

| Index | Value |
|---:|---:|
| 0 | 0 |
| 1 | 11 |
| 2 | 22 |
| 3 | 33 |
| 4 | 44 |

The assignment `b = a` copies the pointer value. It does not allocate another array.

Before freeing, both `a` and `b` point to the same heap allocation.

### Memory map before free

| Object | Storage | Meaning |
|---|---|---|
| `a` | Stack | Pointer to heap array |
| `b` | Stack | Same address as `a` |
| Integer array | Heap | Five integers |

The call `free(a)` releases the heap allocation. It does not automatically set `b` to NULL.

The subsequent read `b[2]` and write `b[3] = 1234` access memory after its lifetime has ended. These are use-after-free errors and cause undefined behavior.

The program may print old-looking values, crash, or behave differently on different runs. A crash is not guaranteed.

A pointer variable and the allocation it points to are separate objects. Freeing the allocation does not remove the pointer variable from the stack.

## 4. Crash Example: NULL Pointer Dereference

In `main`, the variable `n` is initialized to zero.

The call `allocate_numbers(n)` enters the condition:

    if (n <= 0)
        return NULL;

Therefore, `nums` receives NULL.

The next statement is:

    nums[0] = 42;

This attempts to write through a NULL pointer. It is undefined behavior and the observed run ends with a segmentation fault.

### Memory map

| Object | Storage | Value |
|---|---|---|
| `n` | Stack | 0 |
| `nums` | Stack | NULL |
| `arr` inside allocate_numbers | Stack | NULL |
| Requested integer array | Heap | Not allocated |

Because the function returns before calling `malloc`, no heap array is allocated.

The program does not reach `free(nums)`.

A correct program must check the returned pointer before dereferencing it:

    nums = allocate_numbers(n);
    if (nums == NULL)
        return 1;

## 5. AI Explanation Review and Correction

### Initial AI explanation (incorrect)

"After free(a), both pointer variables a and b are automatically set to NULL."

### Correction

This explanation is incorrect.

`free(a)` releases the allocated heap block. It does not automatically change other pointer variables that contain the same address.

The pointer variable `b` still exists, but it must not be used to access the released allocation. Accessing the freed memory through `b` is undefined behavior.

The correct lesson is that freeing memory does not automatically update aliases. The programmer must manage ownership and ensure that no dangling pointer is used.

## 6. Key Lessons

- Stack memory holds local variables and function call frames.
- Recursive calls create separate stack frames.
- Heap memory is allocated dynamically using functions such as malloc.
- A pointer variable and the memory it points to are different objects.
- Multiple pointers can alias the same heap allocation.
- Every successful heap allocation must be released appropriately.
- Freeing memory ends the allocation's lifetime; it does not automatically clear every pointer to it.
- Dereferencing NULL or using freed memory results in undefined behavior.
- Runtime addresses can vary between executions.

### Heap Ownership

The function that successfully creates a heap allocation must
ensure that the allocation has a clear owner responsible for
releasing it with free() when it is no longer needed.

In this example, main receives the Person pointers returned by
person_new and is responsible for cleaning up the Person objects
and their separately allocated name buffers.

Each allocation has its own lifetime. Freeing a Person structure
does not automatically free the memory referenced by its name
pointer. Both allocations must be released separately.

Ownership must be transferred explicitly if another function
or component becomes responsible for freeing an allocation.
