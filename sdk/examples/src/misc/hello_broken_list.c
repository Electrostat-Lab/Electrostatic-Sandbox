#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    const size_t LIST_STRUCT_SIZE = (sizeof(void *) * 3) + 
                                    sizeof(list_type) + 
                                            sizeof(collision_scheme) + 
                                                sizeof(memory_partition) +
                                                        sizeof(uint64_t) * 3;
    const uint64_t N_ELEMENTS = 201;

    list *buffer = calloc(1, LIST_STRUCT_SIZE);
    if (NULL == buffer) {
        fprintf(stderr, "Failed to allocate buffer %s\n", 
            strerror(errno));
        return EUNDEFINEDBUFFER;
    }

    //
    // #include <electronetsoft/arithmos/list/list_companion.h>
    // ...
    //
    // struct list {
    //     list_element *elements;
    //     list_operations *operations;
    //     list_processors *processors;
    //     list_type type;
    //     collision_scheme col_scheme;
    //     memory_partition elements_memory;
    //     uint64_t position;
    //     uint64_t capacity;
    //     uint64_t hash_key;
    // };
    //
    // HACKS! Using the C99 Contiguous Buffer Memory Model 
    // (not recommended in production!),

    void *address = buffer; // damp the incomplete type errors!

    list_type *type = 
            ((list_type *) (address + sizeof(void *) * 3));
    *type = CONTIGUOUS_BUFFER;

    collision_scheme *col_scheme = 
            ((collision_scheme *) (address + sizeof(void *) * 3) + 
                                            sizeof(list_type));
    *col_scheme = ALLOW_DUPLICATES;

    uint64_t *capacity = 
            ((uint64_t *) (address + LIST_STRUCT_SIZE - sizeof(uint64_t) * 2));
    *capacity = N_ELEMENTS;

    list_element **elements = 
                    ((list_element **) (address + 0));
    *elements = calloc(N_ELEMENTS, sizeof(list_element));

    if (NULL == *elements) {
        free(buffer);
        buffer = NULL;
        return EUNDEFINEDBUFFER;
    }
    
    list_operations **operations = 
                    ((list_operations **) (address + sizeof(void *)));
    *operations = calloc(1, sizeof(list_operations));

    if (NULL == *operations) {
        free(*elements);
        *elements = NULL;

        free(buffer);
        buffer = NULL;
        return EUNDEFINEDBUFFER;
    }

    list_processors **processors = 
                    ((list_processors **) (address + sizeof(void *) * 2));
    *processors = calloc(1, sizeof(list_processors));

    if (NULL == *processors) {
        free(*operations);
        *operations = NULL;

        free(*elements);
        *elements = NULL;

        free(buffer);
        buffer = NULL;
        return EUNDEFINEDBUFFER;
    }

    status_code __code = list_initialize(buffer);
    if (PASS != __code) {
        // you may deallocate on failure
        // but you don't have to anymore
        // as the API will reclaim the 
        // resources it has obtained 
        // earlier 
        // However, if you do a deallocate(...)
        // nothing will take action and the 
        // command will fail safely without 
        // a double free with a return status 
        // of EUNDEFINEDBUFFER
        fprintf(stderr, "Failed to initialize buffer %p %p %lu\n", 
            *operations, *elements, *capacity);
        list_deallocate(&buffer);
        return __code;
    }
   

    // Get the address of the capacity

    __code = (*operations)->add(buffer, &(list_element) {
        .data = "Hello Hacks!",
    });
    if (PASS != __code) {
        fprintf(stderr, "Failed to add items: %d\n", __code);
        list_deallocate(&buffer);
        return __code;
    }

    fprintf(stdout, "Iteration on a list of %lu capacity\n",
                         *capacity);
    
    for (uint64_t i = 0; i < *capacity; i++) {
        fprintf(stdout, "Iteration: %s\n", 
                    (const char *) (*elements)[i].data);
    }

    __code = list_deallocate(&buffer);
    if (PASS != __code) {
        return __code;
    }

    return 0;
}