#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_insert_overwrite(list *buffer,
                                           list_element *element,
                                           uint64_t index) {
    if (NULL == buffer || NULL == buffer->elements ||
            NULL == element || 0 == buffer->capacity) {
        return EUNDEFINEDBUFFER;
    }

    // preprocessor automata -- Buffer Size Validation Stage and recorrection algorithm
    status_code __code = PASS;

    if (0 != buffer->capacity && index >= buffer->capacity) {
        // run a stretching algorithm
        // the stretching algorithm
        __code = list_stretch_capacity(buffer, &list_insert_overwrite);
        if (PASS != __code && INVALID_OP != __code) {
            return __code;
        }
    }

    list_element *buffer_element = buffer->elements + index;

    // preprocessor automata -- Collision Detection and callbacks
    if (NULL != buffer_element->data) {
        if (NULL != buffer->processors &&
            NULL != buffer->processors->on_collision_overwrite) {
            __code = 
                buffer->processors->on_collision_overwrite(buffer, index, element);
        }
    }

    // processor automata -- Insertion of the new element
    buffer_element->data = element->data;
    buffer_element->metadata = element->metadata;
    buffer_element->size = element->size;
    buffer_element->type = element->type;

    return __code;
}