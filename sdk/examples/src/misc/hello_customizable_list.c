/*

Simple example code for: Usage of customizable lists of type "CONTIGUOUS_BUFFER"
A simple program that makes a list, add data to it in different places and delete
data in some place. A simple test of the list capabilities

>>> Design Philosophy: This list - abstractly - is a dynamic contiguous 
    buffer of pointers that point to user data wherever this data was stored
    (On Stack or Heap .. User's choice). The list just handles pointers order 

This list implementation is built (by pavl-g) for hashmaps to work with hashing function
(also the naming is done according to that) so don't use it like an std::vector 
(although in some cases it can work as a vector)
To know the operations you can do on this list check out "list_operations"
in "list.h" header file

>>> Notes:
1) List accepts only elements of type: list_element
    (struct list_element) so before any operation put your data inside "list_element"s
2) You still can't initialize the list directly with more than one element
    (you have to add them one by one)
3) The "list" you declared is a struct containing a pointer called elements 
    that will hold the first list_element in your list contiguous buffer
    This enables moving between elements by using
    pointer arithmetics or array indexing on this pointer
4) You have to allocate the memory for the list elements yourself
    and return the address to (elements *) (Tested on Heap .. maybe on Stack ?)
5) After declaring a list struct, you first have to specify a type 
    (only CONTIGUOUS_BUFFER for now)
    Secondly, initialize its "list_operations" with list_operations of your own
    Third, Specify a capacity (deal with "capacity" as an initial size of new list)
    Lastly, initialize the list struct with correct (CONTIGUOUS_BUFFER)
    functions using init_list() after allocating memory
6) You can't insert an element in a place in the middle without overwriting
    the original element at that place (for hashmap reasons) so you have
    to shift the elements yourself, empty that place and then insert
7) All operations return a status code to check for errors (separated from main() return)
    (WORK IN PROGRESS !)
8) Position is the index of the element (((The element to-be-added)))
    (last added element + 1)
9) You can use Position as the size of elements containing actual data at any time
10) Compiling using electrostatic-sandbox command is down below
11) iterator_info is a struct used solely for iteartion on the list
12) You should NOT modify capacity (after first initialization) or position
    (This is not intended because they are private data .. Should be "encapsulated")

*/

#include "electronetsoft/util/types.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <electronetsoft/arithmos/adt/list.h>

#define MY_INITIAL_CAPACITY 10
 
static inline status_code printListValues(list *userList, 
                            iterator_info info, 
                            list_element *current)
{
    // for debugging
    // In order to get the data: dereference (list_elements *) by array index
    //                        -> access data pointer by using "."
    //                        -> cast (data) generic pointer to (int *)
    //                        -> dereference (data) using "*"
    if (NULL == current->data) {
        return PASS;
    }
    printf("Element %lu : %d\n", info.index, *(int *)(current->data));
    printf("========================================\n");
    return PASS;
}

int main(void)
{
    printf("\n========================================\n");

    // Initial data (integers on Stack)
    int values[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    list_element myData[MY_INITIAL_CAPACITY]; // Remember: list only takes list_element
    for (int i = 0; i < MY_INITIAL_CAPACITY; i++)
    {
        myData[i].data = &values[i];
    }

    // STEP 1) Declare the list pointer, allocate the list and initialize its operations
    list *myList = NULL;
    status_code __code = list_allocate(&myList, 
        CONTIGUOUS_BUFFER, ALLOW_DUPLICATES, MY_INITIAL_CAPACITY);
    if (PASS != __code) {
        return __code;
    }
    

    // STEP 2) initialize the function table operations based on the type
    __code = list_initialize(myList);
    if (PASS != __code) {
        list_deallocate(&myList);
        return __code;
    }

    // STEP 3) Get List Attributes
    // Get the allocated and initialized operations pointer
    list_operations *operations = NULL;
    __code = list_get_operations(myList, &operations);
    if (PASS != __code) {
        list_deallocate(&myList);
        return __code;
    }

    // Get the current list capacity
    uint64_t capacity = 0;
    __code = list_get_capacity(myList, &capacity);
    if (PASS != __code) {
        list_deallocate(&myList);
        return __code;
    }

    // Add myData to the allocated list buffer
    for (int i = 0; i < capacity; i++)
    {
        if (PASS != operations->add(myList, &myData[i]))
        {
            printf("ERROR: Could not add an item\n");
            list_deallocate(&myList);
            return -1;
        }
    }

    // Get the current buffer position
    uint64_t position = 0;
    __code = list_get_position(myList, &position);
    if (PASS != __code) {
        list_deallocate(&myList);
        return __code;
    }

    printf("List initialized with data!\n");
    printf("Index of next element to be added : [%lu]\n", position);
    
    __code = operations->iterator(myList, (iterator_info) {
        .index = 0,
        .rate = 1,
        .length = position
    }, &printListValues);
    if (PASS != __code) {
        list_deallocate(&myList);
        return __code;
    }

    // Add 99 (int on stack) at the end of the list
    int newLast_int = 99;
    list_element newLast_element = {0};
    newLast_element.data = &newLast_int;

    if (PASS != operations->add(myList, &newLast_element))
    {
        printf("ERROR: Could not add an item\n");
        list_deallocate(&myList);
        return -1;
    }

    // Update the current buffer position
    __code = list_get_position(myList, &position);
    if (PASS != __code) {
        list_deallocate(&myList);
        return __code;
    }

    printf("Added 99 at the end!\n");
    printf("Index of next element to be added : [%lu]\n", position);
    __code = operations->iterator(myList, (iterator_info) {
        .index = 0,
        .rate = 1,
        .length = position
    }, &printListValues);
    if (PASS != __code) {
        list_deallocate(&myList);
        return __code;
    }

    // Insert 67 (int on heap) in the middle
    int *newMid_int = malloc(sizeof(int));
    *newMid_int = 67;
    list_element newMid_element = {0};
    newMid_element.data = newMid_int;

    if (PASS != operations->insert_overwrite(myList, &newMid_element, 5))
    {
        printf("ERROR: Could not insert an item\n");
        list_deallocate(&myList);
        return -1;
    }

    // update position
    __code = list_get_position(myList, &position);
    if (PASS != __code) {
        list_deallocate(&myList);
        return __code;
    }

    printf("Inserted 67 in index 5!\n");
    printf("Index of next element to be added : [%lu]\n", position);
    __code = operations->iterator(myList, (iterator_info) {
        .index = 0,
        .rate = 1,
        .length = position
    }, &printListValues);
    if (PASS != __code) {
        list_deallocate(&myList);
        return __code;
    }

    // Delete the second element
    if (PASS != operations->remove_by_index(myList, 1))
    {
        printf("ERROR: Could not delete an item\n");
        list_deallocate(&myList);
        return -1;
    }

    // Update position
    __code = list_get_position(myList, &position);
    if (PASS != __code) {
        list_deallocate(&myList);
        return __code;
    }

    printf("Deleted the second element!\n");
    printf("Index of next element to be added : [%lu]\n", position);
    __code = operations->iterator(myList, (iterator_info) {
        .index = 0,
        .rate = 1,
        .length = position
    }, &printListValues);
    if (PASS != __code) {
        list_deallocate(&myList);
        return __code;
    }

    free(newMid_int);
    list_deallocate(&myList);
    return 0;
}

/*

>>> Compiling:
* Go to (cd to) root directory of SDK before compiling
* Copy this line and paste in your terminal:
./helper-scripts/ci-cd/test-electrostatic.sh "misc/hello_customizable_list.c" "hello_customizable_list"
* Use valgrind mem-check tool:
valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes \
--track-fds=all --verbose \
--num-callers=40 --error-exitcode=1 \
./sdk/examples/cmake-build/linux/x86-64/hello_customizable_list.elf
*/