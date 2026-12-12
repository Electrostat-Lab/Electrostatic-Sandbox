#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>
#include <stdint.h>

status_code list_initialize(list **buffer, list_type type, 
            collision_scheme col_scheme, list_element *elements, uint64_t n_elements) {
    if (NULL == buffer) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL != *buffer) {
        return EBUFFER_EXISTS;
    }

    if (0 == n_elements) {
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

    const uint64_t capacity = n_elements << 2; // make the capacity a power of 2 multiple of
                                        // the number of elements
    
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
        __code = contiguous_buffer_initialize(*buffer, elements, n_elements);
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