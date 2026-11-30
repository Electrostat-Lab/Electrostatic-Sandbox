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
3) How to make the list:
    - Declare a list pointer
    - Allocate the list using list_allocate()
    - Initialize the list with correct functions table based on its type using list_initialize()
    - Get this function table on a list_operations pointer of your own using list_get_operations()
    - Do operations on your list using this variable
4) You can't insert an element in a place in the middle without overwriting
    the original element at that place (for hashmap reasons) so you have
    to shift the elements yourself, empty that place and then insert
5) All operations return a status code to check for errors (separated from main() return)
6) Position is the index of the element to-be-added (last added element + 1)
7) You can use Position as the size of elements containing actual data at any time
    but you have to get it first using list_get_position() and update it
    every time before using it (the function get you a copy of its value)
8) Compiling and valgrind-testing using electrostatic-sandbox commands are down below
9) iterator_info is a struct used solely for iteartion on the list
    (not used here because of simplicity of this program)

*/

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <electronetsoft/arithmos/adt/list.h>
#include "electronetsoft/util/types.h"

#define MY_INITIAL_CAPACITY 10

// Global status code to recieve resulting code for any operation:
status_code S_CODE = PASS;

// Very simple iterator that only prints values of list (in context of this program only)
static status_code printListValues(list *userList, list_operations *ops, uint64_t pos)
{
    // temporary list_element to recieve contents of the selected element in the loop
    list_element tmp = {0};

    for (int i = 0; i < pos; i++)
    {
        S_CODE = ops->get(userList, i, &tmp);
        if (PASS != S_CODE) // Check for getting the selected element
        {
            return S_CODE;
        }

        if (NULL == tmp.data) // Check if selected element is NULL
        {
            return PASS;
        }

        printf("Element %d : %d\n", i, *(int *)(tmp.data)); // Get actual data
    }

    printf("________________________________________\n");
    return PASS;
}

int main(void)
{
    printf("\n========================================\n");

    // Initial data (integers on Stack)
    int values[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Remember: list only takes list_element
    // "list_element"s pointing at the int values
    list_element myData[MY_INITIAL_CAPACITY];
    for (int i = 0; i < MY_INITIAL_CAPACITY; i++)
    {
        myData[i].data = &values[i];
    }


    // STEP 1) Declare the list pointer and allocate the list
    list *myList = NULL;
    S_CODE = list_allocate(&myList, CONTIGUOUS_BUFFER, ALLOW_DUPLICATES, MY_INITIAL_CAPACITY);
    if (PASS != S_CODE)
    {
        return S_CODE;
    }
    // P.S: Could be implemented better using struct list instead of its pointer
    

    // STEP 2) Initialize the function table operations based on the type
    S_CODE = list_initialize(myList);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
    }


    // STEP 3) Get the correct operations initialized above using a pointer of your own
    list_operations *operations = NULL;
    S_CODE = list_get_operations(myList, &operations);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
    }


    // Get the current list capacity ("size") so we can populate the list with data using for loop
    uint64_t capacity = 0;
    S_CODE = list_get_capacity(myList, &capacity);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
    }

    // Add myData to the allocated list buffer
    for (int i = 0; i < capacity; i++)
    {
        if (PASS != operations->add(myList, &myData[i]))
        {
            printf("ERROR: Could not add an item\n");
            list_deallocate(&myList);
            return S_CODE;
        }
    }

    // Get the current buffer position
    uint64_t position = 0;
    S_CODE = list_get_position(myList, &position);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
    }
    printf("List initialized with data!\n");
    printf("Index of next element to be added : [%lu]\n", position);
    
    S_CODE = printListValues(myList, operations, position);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
    }

    // Add 99 (int on stack) at the end of the list
    int newLast_int = 99;
    list_element newLast_element = {0};
    newLast_element.data = &newLast_int;

    if (PASS != operations->add(myList, &newLast_element))
    {
        printf("ERROR: Could not add an item\n");
        list_deallocate(&myList);
        return S_CODE;
    }

    // Update the current buffer position
    S_CODE = list_get_position(myList, &position);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
    }
    printf("Added 99 at the end!\n");
    printf("Index of next element to be added : [%lu]\n", position);
    
    S_CODE = printListValues(myList, operations, position);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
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
        return S_CODE;
    }

    // update position
    S_CODE = list_get_position(myList, &position);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
    }
    printf("Inserted 67 in index 5!\n");
    printf("Index of next element to be added : [%lu]\n", position);
    
    S_CODE = printListValues(myList, operations, position);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
    }

    // Delete the second element
    if (PASS != operations->remove_by_index(myList, 1))
    {
        printf("ERROR: Could not delete an item\n");
        list_deallocate(&myList);
        return S_CODE;
    }

    // Update position
    S_CODE = list_get_position(myList, &position);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
    }
    printf("Deleted the second element!\n");
    printf("Index of next element to be added : [%lu]\n", position);
    
    S_CODE = printListValues(myList, operations, position);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
    }

    free(newMid_int); // free the heap integer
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