/*

Simple example code for: Usage of customizable lists of type "CONTIGUOUS_BUFFER"
A simple program that makes a list, add data to it in different places and delete
data in some place. A simple test of the list capabilities

>>> Design Philosophy: This list - abstractly - is a dynamic contiguous 
    buffer of pointers that point to user data wherever this data was stored
    (On Stack or Heap .. User's choice). The list just handles pointers order 

This list implementation is built (by pavl-g)
To know the operations you can do on this list check out "list_operations"
in "list.h" header file

>>> Notes:
1) List accepts only elements of type: list_element
    (struct list_element) so before any operation put your data inside "list_element"s
2) How to make the list:
    - Declare a list pointer
    - Allocate the list using list_allocate()
3) You can't insert an element in a place in the middle without overwriting
    the original element at that place (for hashmap reasons) so you have
    to shift the elements yourself, empty that place and then insert
4) All operations return a status code to check for errors (separated from main() return)
5) Position is the index of the element to-be-added (last added element + 1)
6) Compiling and valgrind-testing using electrostatic-sandbox commands are down below
7) iterator_info is a struct used solely for iteartion on the list
    (not used here because of simplicity of this program)

*/

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <electronetsoft/arithmos/adt/list.h>
#include "electronetsoft/util/types.h"

#define MY_INITIAL_CAPACITY 10
 
// Global status code to recieve resulting code for any operation:
status_code S_CODE = PASS;

// Very simple iterator that only prints values of list (in context of this program only)
static status_code printListValues(list *userList, const uint64_t *capacity)
{
    // temporary list_element to recieve contents of the selected element in the loop
    list_element tmp_selected = {0};

    for (int i = 0; i < *capacity; i++)
    {
        // Get the current list_element in this iteration and copy it to our temporary list_element
        S_CODE = list_get(userList, i, &tmp_selected);
        if (PASS != S_CODE)
        {
            return S_CODE;
        }

        if (NULL == tmp_selected.data)
        {
            printf("Element %d : \n", i);
            continue;
        }

        printf("Element %d : %d\n", i, *(int *)(tmp_selected.data)); // Get actual data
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


    // Get the current list capacity ("size") using a pointer of your own
    // so we can populate the list with data using for loop
    const uint64_t *capacity = NULL;
    S_CODE = list_get_capacity_address(myList, &capacity);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
    }

    // Add myData to the allocated list buffer
    for (int i = 0; i < *capacity; i++)
    {
        S_CODE = list_add(myList, &myData[i]);
        if (PASS != S_CODE)
        {
            printf("ERROR: Could not add an item\n");
            list_deallocate(&myList);
            return S_CODE;
        }
    }

    printf("List initialized with data!\n");
    
    S_CODE = printListValues(myList, capacity);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
    }

    // Add 99 (int on stack) at the end of the list (using list_add)
    int newLast_int = 99;
    list_element newLast_element = {0};
    newLast_element.data = &newLast_int;

    S_CODE = list_add(myList, &newLast_element);
    if (PASS != S_CODE)
    {
        printf("ERROR: Could not add an item\n");
        list_deallocate(&myList);
        return S_CODE;
    }

    printf("Added 99 at the end!\n");

    S_CODE = printListValues(myList, capacity);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
    }

    // Insert 923 (int on heap) in an index in the middle
    int *newMid_int = malloc(sizeof(int));
    *newMid_int = 923;
    int newMid_int_insertionIndex = 5;
    list_element newMid_element = {0};
    newMid_element.data = newMid_int;

    S_CODE = list_insert_overwrite(myList, &newMid_element, newMid_int_insertionIndex);
    if (PASS != S_CODE)
    {
        printf("ERROR: Could not insert an item\n");
        list_deallocate(&myList);
        free(newMid_int); // free the heap integer
        return S_CODE;
    }

    printf("Inserted 923 in index %d!\n", newMid_int_insertionIndex);

    S_CODE = printListValues(myList, capacity);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
    }

    // Delete the second element
    S_CODE = list_remove_by_index(myList, 1);
    if (PASS != S_CODE)
    {
        printf("ERROR: Could not delete an item\n");
        list_deallocate(&myList);
        return S_CODE;
    }

    printf("Deleted the second element!\n");

    S_CODE = printListValues(myList, capacity);
    if (PASS != S_CODE)
    {
        list_deallocate(&myList);
        return S_CODE;
    }

    list_deallocate(&myList);
    free(newMid_int); // free the heap integer
    return 0;
}

/*

>>> Compiling:
* Go to (cd to) root directory of SDK before compiling
* Select the "Test hello_customizable_list" configuration from Run and Debug & run it .. OR:
  Copy this line and paste in your terminal:
./helper-scripts/ci-cd/test-electrostatic.sh "misc/hello_customizable_list.c" "hello_customizable_list"

* Use valgrind mem-check tool:
valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes \
--track-fds=all --verbose \
--num-callers=40 --error-exitcode=1 \
./sdk/examples/cmake-build/linux/x86-64/hello_customizable_list.elf
*/