#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_insert(list *buffer,
                                 list_element *element,
                                 uint64_t index) {
    // preprocessor automata -- Input Validation stage
    if (NULL == buffer || NULL == element) {
        return EUNDEFINEDBUFFER;
    }

    // preprocessor automata -- Buffer Size Validation Stage and recorrection algorithm
    status_code __code;

    if (0 != buffer->capacity && index >= buffer->capacity) {
        // run a stretching algorithm
        // the stretching algorithm
        __code = list_stretch_capacity(buffer, &list_insert);
        if (PASS != __code && INVALID_OP != __code) {
            return __code;
        }
    }

    list_element *buffer_element = buffer->elements + index;

    // preprocessor automata -- Collision Detection and callbacks
    if (NULL != buffer_element->data) {
        if (NULL != buffer->processors &&
            NULL != buffer->processors->on_collision) {
            __code = buffer->processors->on_collision(buffer, index, element);

            if (PASS != __code) {
                return __code;
            }
        }
        return PASS;
    }

    // processor automata -- Insertion of the new element
    // deep copy data to the existing buffer
    buffer_element->data = element->data;
    buffer_element->size = element->size;
    buffer_element->metadata = element->metadata;
    buffer_element->type = element->type;

    return PASS;
}