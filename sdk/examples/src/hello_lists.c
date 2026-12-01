/**
 * @brief A techdemo showcasing the use of dynamic contiguous buffers of the ElectroNetSoft Arithmos Framework.
 * @copyright GPLv3 Clause License ElectroNetSoft, Arithmos, The Electrostatic-Sandbox SDK project.
 * @author pavl_g
 */
#include <electronetsoft/util/types.h>
#include <alloca.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <electronetsoft/arithmos/adt/list.h>

/**
 * Dispatched by the API callers callbacks when an "iterate" command
 * is executed to examine the data buffer items.
 *
 * @param buffer the data buffer of interest
 * @param element the current item of iteration
 */
status_code iterator_callback(list *buffer, iterator_info info, list_element *element) {
    printf("Index at %lu = %p\n", info.index, element->data);
    return PASS;
}

int main() {

    // Preprocessing automata (pre-init phase) -- memory allocation
    list *buffer = NULL;
    
    status_code __code = list_allocate(&buffer, CONTIGUOUS_BUFFER, ALLOW_DUPLICATES, 
                                    (8 << 2) + 1);
    if (PASS != __code) {
        fprintf(stderr, "Failed to allocate: %d\n", __code);
        return __code;
    }

    // Preprocessing automata (initialization phase) -- list initialization
    __code = list_initialize(buffer);
    if (PASS != __code) {
        fprintf(stderr, "Failed to initialize: %d\n", __code);
        list_deallocate(&buffer);
        return __code;
    }

    list_operations *operations;
    __code = list_get_operations(buffer, &operations);
    if (PASS != __code) {
        list_deallocate(&buffer);
        return __code;
    }

    // Processing automata -- Data Write (adding items)
    status_code _code1 = PASS;
    for (int i = 0; i < 100; i++) {
        list_element *element = alloca(sizeof(list_element));
        int *test_data = alloca(sizeof(int));
        *test_data = 260 + i;
        element->data = test_data;

        _code1 = operations->add(buffer, element);
        if (PASS != __code) {
            list_deallocate(&buffer);
            return __code;
        }
    }

    const uint64_t *capacity = NULL;
    __code = list_get_capacity_address(buffer, &capacity);
    if (PASS != __code) {
        list_deallocate(&buffer);
        return __code;
    }

    // Processing automata -- Data Read and Printing items
    __code = operations->iterator(buffer,
                                (iterator_info) {
                                    .index = 0,
                                    .length = *capacity,
                                    .rate = 1
                                }, &iterator_callback);
    if (PASS != __code) {
        perror("Failure to iterate\n");
        list_deallocate(&buffer);
        return __code;
    }

    // Processing automata -- Test remove
    __code = operations->remove_by_index(buffer, 10);
    if (PASS != __code) {
        perror("Failed to remove item\n");
        list_deallocate(&buffer);
        return __code;
    } 
    __code = operations->iterator(buffer,
                                (iterator_info) {
                                        .index = 0,
                                        .length = *capacity,
                                        .rate = 1
                                }, &iterator_callback);
    if (PASS != __code) {
        list_deallocate(&buffer);
        return __code;
    }

    // post-processing automata -- Buffer destruction and memory release
    // use the updated address of the elements buffer.
    // Warning: free (elements) wrong! Because of reallocation callback processors.
    list_deallocate(&buffer);

    // run:  valgrind -v -s ./sdk/examples/cmake-build/linux/x86-64/hello_lists.elf
    // to examine for memory leaks.

    return 0;
}
