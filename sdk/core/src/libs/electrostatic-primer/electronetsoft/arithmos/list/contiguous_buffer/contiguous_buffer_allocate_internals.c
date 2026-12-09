#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_allocate_internals(list *buffer) {
    if (NULL == buffer) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL != buffer->elements) {
        return EBUFFER_EXISTS;
    }

    if (0 == buffer->capacity) {
        return EBUFFERTURNCATION;
    }

    buffer->elements = calloc(buffer->capacity, sizeof(list_element));

    if (NULL == buffer->elements) {
        return EUNDEFINEDBUFFER;
    }

    buffer->position = 0;
  
    buffer->elements_memory = (memory_partition) {
        .start_address = buffer->elements,
        .end_address = buffer->elements + buffer->capacity // this is dynamic and it needs to be updated on each WRITE operation!
    };

    return PASS;
}

status_code contiguous_buffer_deallocate_internals(list *buffer) {
    if (NULL == buffer ||
        NULL == buffer->elements) {
        return EUNDEFINEDBUFFER;
    }

    free(buffer->elements);
    buffer->elements = NULL;
    
    return PASS;
}