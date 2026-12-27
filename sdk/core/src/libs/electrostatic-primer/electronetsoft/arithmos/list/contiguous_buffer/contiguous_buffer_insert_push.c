#include "electronetsoft/util/types.h"
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_insert_push(list *buffer, list_element *element, uint64_t index) 
{
    if (NULL == buffer || NULL == buffer->elements || NULL == element) 
    {
        return EUNDEFINEDBUFFER;
    }

    // preprocessor automata -- Buffer Size Validation Stage and recorrection algorithm
    status_code __code = PASS;

    if (index >= buffer->capacity) 
    {
        __code = list_stretch_capacity(buffer, &list_insert_push);
        if (PASS != __code && INVALID_OP != __code) {
            return __code;
        }
    }

    list_element *buffer_element = buffer->elements + index;

    // preprocessor automata -- Collision Detection and shifiting to make a gap
    if (NULL != buffer_element->data) 
    {
        __code = list_unsafe_rightshift_items_by_one(buffer, index);
        if (PASS != __code)
        {
            return __code;
        }
    }

    // processor automata -- Insertion of the new element in the new gap
    buffer_element->data = element->data;
    buffer_element->metadata = element->metadata;
    buffer_element->size = element->size;
    buffer_element->type = element->type;

    // processor automata -- Update position
    if (index < buffer->position)
    {
        buffer->position++;
    }
    else
    {
        buffer->position = index + 1;
    }

    return __code;
}