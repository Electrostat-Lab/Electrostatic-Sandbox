#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/util/types.h>

#define N_ELEMENTS 80

/**
 * Dispatched by the API callers callbacks when an "iterate" command
 * is executed to examine the data buffer items.
 *
 * @param buffer the data buffer of interest
 * @param element the current item of iteration
 */
status_code iterator_callback(list *buffer, iterator_info info, list_element *element) {
    printf("Index at %lu = %s\n", info.index, (const char *) element->data);
    return PASS;
}

int main() {
    list *buffer = NULL;
    list_element elements[N_ELEMENTS] = {
        (list_element) {
            .data = "Hello",
        },  
        (list_element) {
            .data = "List Initializer",
        }
    };
    status_code __code = list_initialize(&buffer, CONTIGUOUS_BUFFER, 
                    ALLOW_DUPLICATES, elements, N_ELEMENTS);
    if (PASS != __code) {
        fprintf(stderr, "Error = %d\n", __code);
        return __code;
    }

    //
    // Alternatively, you may use this syntax too
    //
    // status_code __code = list_initialize(&buffer, CONTIGUOUS_BUFFER, 
    //  ALLOW_DUPLICATES, 
    // (list_element[N_ELEMENTS]) {
    //     (list_element) {
    //         .data = "Hello",
    //     },  
    //     (list_element) {
    //         .data = "List Initializer",
    //     }
    // }, N_ELEMENTS);
    //

    const uint64_t *capacity = NULL;
    __code = list_get_capacity_address(buffer, &capacity);
    if (PASS != __code) {
        fprintf(stderr, "Error = %d\n", __code);
        return __code;
    }

    __code = list_iterator(buffer, (iterator_info) {
        .index = 0,
        .length = *capacity,
        .rate = 1
    }, iterator_callback);
    if (PASS != __code) {
        fprintf(stderr, "Error = %d\n", __code);
        return __code;
    }

    __code = list_deallocate(&buffer);
    if (PASS != __code) {
        fprintf(stderr, "Error = %d\n", __code);
        return __code;
    }

    return 0;
}