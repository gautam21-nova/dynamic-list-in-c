Dynamic List Implementation in C
Project Notes & Development Progress

Project: Generic Dynamic List Language: C Standard

==================================================

OVERVIEW

The objective of this project is to develop a dynamic array-based List implementation in C.

The intention is to create a reusable List data structure that behaves similarly to lists in higher-level programming languages while retaining the performance and memory control of C.

The List is designed around a structure containing:

Dynamic memory allocation.
Generic pointer storage (void **).
Function pointers as methods.
C11 _Generic for compile-time type selection.
Hashcode generation.
Automatic capacity expansion.

The broader goal is to build a small generic data structure library with an object-oriented programming style in C.

==================================================

CURRENT IMPLEMENTATION

The List structure currently contains:

a : Hashcode of the List object.
len : Current allocated capacity.
index : Number of stored elements.
ptr : Generic pointer array.

Function pointers (methods):

new()
sethash()
gethash()
add()
remove()
isin_int()
isin_float()
isin_char()
print()
destroy()

The structure is initialized using a construct function and its methods are assigned during initialization.

==================================================

COMPLETED FEATURES

[COMPLETED] 3.1 Dynamic Array Allocation

Initial capacity is 10.
Memory is allocated using malloc().
Elements are stored through void pointers.

[COMPLETED] 3.2 Automatic Capacity Expansion

Capacity doubles when the array becomes full.
realloc() is used to expand the allocated memory.
The original allocation is preserved if realloc fails.

[COMPLETED] 3.3 Element Insertion

Implemented append().
Accepts generic void pointers.
Stores pointers at the next available index.

[COMPLETED] 3.4 Removing the Last Element

Implemented removelast().
Returns the removed element.
Decreases the current element count.
Clears the last pointer slot.

[COMPLETED] 3.5 Hashcode Generation

Implemented hashcode_impl().
Uses rand() to generate a 64-bit hashcode.
Hashcode can be retrieved using gethashcode().

[COMPLETED] 3.6 Element Search

Implemented three separate search functions:

contains_int()
contains_float()
contains_char()

Each function checks whether an element exists in the List.

[COMPLETED] 3.7 C11 Generic Selection

Implemented the _Generic macro:

#define isin(self, data) \
    _Generic((data), \
        int *: (self)->isin_int, \
        float *: (self)->isin_float, \
        char *: (self)->isin_char \
    )(self, data)


This allows the same isin() interface to select different implementations based on the pointer type.

Example:

int a = 10;
float b = 20.5f;
char c = 'A';

isin(&list, &a);
isin(&list, &b);
isin(&list, &c);


[COMPLETED] 3.8 Printing

Implemented toprint().
Currently prints integer elements.

[COMPLETED] 3.9 Memory Destruction

Implemented destroy().
Frees the dynamically allocated pointer array.
Resets the List's internal state.

==================================================

CURRENT PROJECT ARCHITECTURE

The current design follows an object-oriented-inspired approach.

Instead of calling functions directly:

append(&list, &data);


Methods can be called through the List object:

list.add(&list, &data);


Similarly:

list.remove(&list);
list.print(&list);
list.destroy(&list);


The intention is to make the API intuitive and encapsulate the List's operations through function pointers.

==================================================

KNOWN ISSUES AND IMPROVEMENTS

These are important areas to address before considering the implementation stable.

[TODO] 5.1 Missing stdbool.h

The code uses bool, true and false.

Include:

#include <stdbool.h>


[TODO] 5.2 Empty List Removal

removelast() currently accesses index - 1 before properly checking whether the list is empty.

Check:

if (self->index == 0)


before accessing the last element.

[TODO] 5.3 Float and Character Search

Correct the temporary variable types:

float p = *(float *)self->ptr[i];

char p = *(char *)self->ptr[i];


Currently both are declared as int.

[TODO] 5.4 Printing Generic Data

toprint() currently assumes every element is an integer.

Implement type-aware printing or separate printing functions.

[TODO] 5.5 Memory Ownership

Currently, destroy() frees only the pointer array.

The memory occupied by individual elements is not freed.

Decide whether the List should:

Own the elements and free them.
Borrow pointers without freeing the elements.
Support a configurable destructor callback.

[TODO] 5.6 Type Safety

The List currently does not store information about the type of elements it contains.

This means an incorrect search function can interpret memory using the wrong type.

Consider adding a type identifier or type-specific List initialization.

[TODO] 5.7 Null Pointer Validation

Add validation for:

NULL List pointers.
NULL internal arrays.
Invalid element pointers.
Invalid operations after destruction.

[TODO] 5.8 Hashcode Improvements

Consider using a deterministic hash function instead of random numbers.

Also consider whether the hashcode should represent the List object or its contents.

==================================================

FUTURE DEVELOPMENT ROADMAP

PHASE 1: Core List Operations

[ ] add() / append() [ ] remove() [ ] remove_at(index) [ ] insert(index, element) [ ] get(index) [ ] set(index, element) [ ] clear() [ ] size() [ ] capacity() [ ] is_empty()

PHASE 2: Searching and Comparison

[ ] isin() using _Generic [ ] find() [ ] indexof() [ ] count() [ ] remove_value() [ ] Custom comparison callbacks

PHASE 3: Memory Management

[ ] Automatic memory management options [ ] Configurable element destructor [ ] Safe realloc handling [ ] Memory ownership policy [ ] Memory leak testing

PHASE 4: Generic Data Support

[ ] int support [ ] float support [ ] double support [ ] char support [ ] String support [ ] Struct support [ ] Custom user-defined types

PHASE 5: Advanced Features

[ ] Reverse List [ ] Sort List [ ] Copy List [ ] Merge Lists [ ] Slice List [ ] Iterate through elements [ ] Custom sorting callbacks [ ] Custom equality callbacks

PHASE 6: Library Development

[ ] Separate header and source files. [ ] Create list.h. [ ] Create list.c. [ ] Create Makefile. [ ] Write documentation. [ ] Add usage examples. [ ] Add unit tests. [ ] Add error handling. [ ] Create a reusable static library.

==================================================

LONG-TERM OBJECTIVE

The final objective is to create a generic List library in C that provides an easy-to-use interface similar to lists found in languages such as Python, Java and C++.

The library should provide:

Dynamic resizing.
Generic element storage.
Type-aware operations.
Compile-time function selection using _Generic.
Function-pointer-based methods.
Efficient memory management.
Searching and sorting.
Custom user-defined data types.
A clean and reusable API.

An additional goal is to explore how far C can be pushed towards object-oriented programming using structures, function pointers, macros and generic programming.

==================================================

DEVELOPMENT LOG

Completed:

Created the List structure.
Implemented dynamic allocation.
Implemented automatic resizing.
Implemented element insertion.
Implemented removal from the end.
Implemented hashcode generation.
Implemented integer, float and character searching.
Integrated C11 _Generic.
Implemented basic printing.
Implemented destruction.

Current focus:

Improving safety and error handling.
Making the List genuinely generic.
Expanding the available List operations.

==================================================

PERSONAL DEVELOPMENT NOTES

This project is an opportunity to understand:

Pointers and pointer arithmetic.
Dynamic memory allocation.
malloc(), realloc() and free().
Function pointers.
Structures in C.
Generic programming.
C11 _Generic.
Data structure implementation.
Memory ownership and lifetime.
API and library design.

The objective is not simply to implement an array.

The objective is to understand how a reusable data structure library can be designed and implemented from scratch in C.

=========== ANY SUGGESTIONS AND IMPROVEMENTS YOU GOT (- > -), FREE TO IMPLEMENT IN IT ============