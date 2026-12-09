#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_add(list *buffer, list_element *element) {
    if (NULL == buffer || NULL == element) {
        return EUNDEFINEDBUFFER;
    }

    status_code __code;
    
    if (0 != buffer->capacity && buffer->position >= buffer->capacity) {
        // run a stretching algorithm
        // the stretching algorithm
        __code = list_stretch_capacity(buffer, &list_add);
        if (PASS != __code && INVALID_OP != __code) {
            return __code;
        }
    }
    
    list_element *buffer_element = buffer->elements + buffer->position;
    buffer_element->data = element->data;
    buffer_element->metadata = element->metadata;
    buffer_element->size = element->size;
    buffer_element->type = element->type;

    buffer->position += 1;
    __code = contiguous_buffer_memory_update(buffer);
    
    return __code;
}

status_code contiguous_buffer_add_all(list *buffer, list_element *elements, uint64_t n_elements) {
    if (NULL == buffer || NULL == elements) {
        return EUNDEFINEDBUFFER;
    }

    if (0 == n_elements) {
        return EBUFFERTURNCATION;
    }
    
    status_code __code;

    for (uint64_t i = 0; i < n_elements; i++) {
        __code = contiguous_buffer_add(buffer, elements + i);
        if (PASS != __code) {
            return __code;
        }
    }
    
    return PASS;
}