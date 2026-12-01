#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/linked_buffer.h>
#include <stdio.h>
#include <stdlib.h>

// Allocate struct [list] & its struct [list_operations] and use [list_element *] of [list] to allocate the memory buffer
status_code list_allocate(list **buffer, list_type type, 
                          collision_scheme col_scheme, uint64_t capacity) {
    if (NULL == buffer) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL != *buffer) {
        return EBUFFER_EXISTS;
    }

    if (0 == capacity) {
        return EBUFFERTURNCATION;
    }

    if (LINKED_BUFFER != type && CONTIGUOUS_BUFFER != type) {
        return EINCOMPATTYPE;
    }

    if (LINKED_BUFFER == type) {
        // implement here the algorithm for Linked buffers
        return EINCOMPATTYPE;
    }

    *buffer = calloc(1, sizeof(list));
    if (NULL == *buffer) {
        return EUNDEFINEDBUFFER;
    }

    list_operations *operations = calloc(1, sizeof(list_operations));
    if (NULL == operations) {
        free(*buffer);
        *buffer = NULL;
        return EUNDEFINEDBUFFER;
    }

    *(*buffer) = (list) {
        .capacity = capacity,
        .position = 0,
        .type = type,
        .operations = operations,
        .col_scheme = col_scheme,
        .elements = calloc(capacity, sizeof(list_element)),
    };

    if (NULL == (*buffer)->elements) {
        free(*buffer);
        *buffer = NULL;
        free(operations);
        operations = NULL;
        return EUNDEFINEDBUFFER;
    }

    return PASS;
}

// Free ALL allocated memory buffers
status_code list_deallocate(list **buffer) {
    if (NULL == buffer || NULL == *buffer || 
        NULL == (*buffer)->elements || NULL == (*buffer)->operations) {
        return EUNDEFINEDBUFFER;
    }

    free((*buffer)->elements);
    (*buffer)->elements = NULL;

    free((*buffer)->operations);
    (*buffer)->operations = NULL;

    free(*buffer);
    *buffer = NULL;

    return PASS;
}

// Initialize the [list_operations] of the list with the correct set of functions.
// CONTIGUOUS_BUFFER function table or LINKED_BUFFER function table
status_code list_initialize(list *list) {
    if (rvalue(list) == NULL || rvalue(list->elements) == NULL
                || rvalue(list->operations) == NULL) {
        return EUNDEFINEDBUFFER;
    }
    
    if (list->type == CONTIGUOUS_BUFFER) {
        return contiguous_buffer_initialize(list);
    } else if (list->type == LINKED_BUFFER) {
        // NOT IMPLEMENTED YET!
        //return init_linked_buffer(list, elements, table, lifecycle);
    }
    
    return EINCOMPATTYPE;
}

status_code list_set_collision_scheme(list *buffer, collision_scheme col_scheme) {
    if (NULL == buffer || NULL == buffer->elements) {
        return EUNDEFINEDBUFFER;
    }

    if (ALLOW_DUPLICATES != col_scheme && NO_DUPLICATES != col_scheme) {
        return EINCOMPATTYPE;
    }

    buffer->col_scheme = col_scheme;

    return PASS;
}

status_code list_get_collision_scheme(list *buffer, collision_scheme *col_scheme) {
    if (NULL == buffer || NULL == buffer->elements 
            || NULL == col_scheme) {
        return EUNDEFINEDBUFFER;
    }

    *col_scheme = buffer->col_scheme;

    return PASS;
}

status_code list_set_operations(list *buffer, list_operations *operations) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == operations) {
        return EUNDEFINEDBUFFER;
    }

    buffer->operations = operations;
    
    return PASS;
}

// Get the address of [list]'s initialized operations pointer on the passed [list_operations]
status_code list_get_operations(list *buffer, list_operations **operations) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == operations) {
        return EUNDEFINEDBUFFER;
    }

    *operations = buffer->operations;
    
    return PASS;
}

status_code list_get_position(list *buffer, uint64_t *position) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == position) {
        return EUNDEFINEDBUFFER;
    }

    *position = buffer->position;

    return PASS;
}

status_code list_get_capacity(list *buffer, uint64_t *capacity) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == capacity) {
        return EUNDEFINEDBUFFER;
    }

    *capacity = buffer->capacity;

    return PASS;
}

status_code list_get_hashkey(list *buffer, uint64_t *hash_key) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == hash_key) {
        return EUNDEFINEDBUFFER;
    }

    *hash_key = buffer->hash_key;

    return PASS;
}
status_code list_get_memory_buffer(list *buffer, memory_partition *elements_memory) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == elements_memory) {
        return EUNDEFINEDBUFFER;
    }

    *elements_memory = buffer->elements_memory;

    return PASS;
}
status_code list_get_type(list *buffer, list_type *type) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == type) {
        return EUNDEFINEDBUFFER;
    }

    *type = buffer->type;

    return PASS;
}