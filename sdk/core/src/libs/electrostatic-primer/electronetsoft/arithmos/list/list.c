#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/linked_buffer.h>
#include <stdio.h>
#include <stdlib.h>

// Allocate struct [list] & its structs [list_operations] & [list_processors] 
// and use [list_element *] of [list] to allocate the memory buffer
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

    //
    // Note: this is essentially the same as saying
    // (CONTIGUOUS_BUFFER != type && LINKED_BUFFER != type)
    // this is known as De Morgan's Laws of propositional logic
    //
    if (!(CONTIGUOUS_BUFFER == type || LINKED_BUFFER == type)) {
        return EINCOMPATTYPE;
    }

    *buffer = calloc(1, sizeof(list));
    if (NULL == *buffer) {
        return EUNDEFINEDBUFFER;
    }

    *(*buffer) = (list) {
        .col_scheme = col_scheme,
        .capacity = capacity,
        .type = type
    };

    (*buffer)->operations = calloc(1, sizeof(list_operations));
    if (NULL == (*buffer)->operations) {
        free(*buffer);
        *buffer = NULL;
        return EUNDEFINEDBUFFER;
    }

    (*buffer)->processors = calloc(1, sizeof(list_processors));
    if (NULL == (*buffer)->processors) {
        free((*buffer)->operations);
        (*buffer)->operations = NULL;

        free(*buffer);
        *buffer = NULL;
        return EUNDEFINEDBUFFER;
    }

    status_code __code = EUNDEFINEDBUFFER;

    if (CONTIGUOUS_BUFFER == (*buffer)->type) {
        __code = contiguous_buffer_allocate_internals(*buffer); // Allocation of memory buffer of [list_element]s
    } else if (LINKED_BUFFER == (*buffer)->type) {
        // NOT IMPLEMENTED YET!
    } 

    // postprocessor automata -- failure to allocate internal buffers
    // as an EINCOMPATTYPE or other errors
    if (PASS != __code) {
        free((*buffer)->processors);
        (*buffer)->processors = NULL;

        free((*buffer)->operations);
        (*buffer)->operations = NULL;

        free(*buffer);
        *buffer = NULL;
    }

    return __code;
}

// Free ALL allocated memory buffers
status_code list_deallocate(list **buffer) {
    if (NULL == buffer || NULL == *buffer || 
        NULL == (*buffer)->elements || NULL == (*buffer)->operations ||
        NULL == (*buffer)->processors) {
        return EUNDEFINEDBUFFER;
    }

    status_code __code = EINCOMPATTYPE;

    if (CONTIGUOUS_BUFFER == (*buffer)->type) {
        __code = contiguous_buffer_deallocate_internals(*buffer); // Deallocation of [list_element]s buffer
    } else if (LINKED_BUFFER == (*buffer)->type) {
        // NOT IMPLEMENTED YET!
    } else {
        return __code;
    }

    free((*buffer)->processors);
    (*buffer)->processors = NULL;

    free((*buffer)->operations);
    (*buffer)->operations = NULL;

    free(*buffer);
    *buffer = NULL;

    return __code;
}

// Initialize the [list_operations] of the list with the correct set of functions.
// CONTIGUOUS_BUFFER function table or LINKED_BUFFER function table
status_code list_initialize(list *buffer) {
    if (NULL == buffer || NULL == buffer->elements
                || NULL == buffer->operations) {
        return EUNDEFINEDBUFFER;
    }
    
    status_code __code = EINCOMPATTYPE;

    if (CONTIGUOUS_BUFFER == buffer->type) {
        __code = contiguous_buffer_initialize(buffer);
    } else if (LINKED_BUFFER == buffer->type) {
        // NOT IMPLEMENTED YET!
    } else {
        return __code;
    }

    if (PASS != __code) {
        list_deallocate(&buffer);
        return __code;
    } 
    
    return PASS;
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

// Get the value of [list_operations *] (of type memory address) from within [struct list]
status_code list_get_operations(list *buffer, list_operations **operations) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == operations) {
        return EUNDEFINEDBUFFER;
    }

    *operations = buffer->operations;
    
    return PASS;
}

// Get value (of type unsigned int64) of [position] field within [struct list]
status_code list_get_position(list *buffer, uint64_t *position) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == position) {
        return EUNDEFINEDBUFFER;
    }

    *position = buffer->position;

    return PASS;
}

// Get value (of type unsigned int64) of [capacity] field within [struct list]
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

// Get a reference (address) to [position] field within [struct list]
status_code list_get_position_address(list *buffer, const uint64_t **position) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == position) {
        return EUNDEFINEDBUFFER;
    }

    *position = &(buffer->position);

    return PASS;
}

// Get a reference (address) to [capacity] field within [struct list]
status_code list_get_capacity_address(list *buffer, const uint64_t **capacity) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == capacity) {
        return EUNDEFINEDBUFFER;
    }

    *capacity = &(buffer->capacity);

    return PASS;
}

status_code list_get_hashkey_address(list *buffer, const uint64_t **hash_key) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == hash_key) {
        return EUNDEFINEDBUFFER;
    }

    *hash_key = &(buffer->hash_key);

    return PASS;
}

status_code list_get_memory_buffer_address(list *buffer, 
                const memory_partition **elements_memory) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == elements_memory) {
        return EUNDEFINEDBUFFER;
    }

    *elements_memory = &(buffer->elements_memory);

    return PASS;
}

// Get a reference to [list_operations *] field within [struct list]
status_code list_get_operations_address(list *buffer, const list_operations ***operations) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == operations) {
        return EUNDEFINEDBUFFER;
    }

    *((list_operations ***) operations) = &(buffer->operations);
    
    return PASS;
}

