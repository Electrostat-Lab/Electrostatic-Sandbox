#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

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

    (*buffer)->processors = calloc(1, sizeof(list_processors));
    if (NULL == (*buffer)->processors) {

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

        free(*buffer);
        *buffer = NULL;
    }

    return __code;
}

status_code list_deallocate(list **buffer) {
    if (NULL == buffer || NULL == *buffer || 
        NULL == (*buffer)->elements ||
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

    free(*buffer);
    *buffer = NULL;

    return __code;
}