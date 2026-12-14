#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>
#include <stdint.h>
#include <string.h>

status_code contiguous_buffer_initialize(list *buffer, list_element *elements, uint64_t n_elements) {
    if (NULL == buffer) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL != buffer->elements) {
        return EBUFFER_EXISTS;
    }

    if (0 == buffer->capacity) {
        return EBUFFERTURNCATION;
    }

    if (NULL == elements || 0 == n_elements) {
        return EUNDEFINEDBUFFER;
    }

    buffer->elements = malloc(buffer->capacity * sizeof(list_element));

    if (NULL == buffer->elements) {
        return EUNDEFINEDBUFFER;
    }

    // perform a deep copy to the data from [elements] to the [buffer->elements]
    list_element *buffer_element;
    for (uint64_t i = 0; i < n_elements; i++) {
        buffer_element = buffer->elements + i;
        buffer_element->data = elements[i].data;
        buffer_element->metadata = elements[i].metadata;
        buffer_element->size = elements[i].size;
        buffer_element->type = elements[i].type;
    }

    buffer->position = n_elements;

    // initialize the remaining bytes to ZERO
    // starting from the starting address [buffer->elements + n_elements] till 
    // [buffer->elements + capacity] end address
    
    // 
    // NB: [buffer->capacity - n_elements] is the number of the remaining
    // bytes after the [buffer->elements + n_elements] start address
    //
    // remaining_bytes = end-address(buffer->elements + capacity) - 
    //                      start-address(buffer->elements + n_elements)
    //                 = capacity - n_elements.
    // size-of-single-buffer = sizeof(list_element)
    // total remaining bytes = sizeof(list_element) * (capacity - n_elements). <<Q.E.D>>
    //
    memset(buffer->elements + n_elements, 0, 
                (buffer->capacity - n_elements) * sizeof(list_element));
  
    buffer->elements_memory = (memory_partition) {
        .start_address = buffer->elements,
        .end_address = buffer->elements + buffer->capacity // this is dynamic and it needs to be updated on each WRITE operation!
    };

    return PASS;
}



