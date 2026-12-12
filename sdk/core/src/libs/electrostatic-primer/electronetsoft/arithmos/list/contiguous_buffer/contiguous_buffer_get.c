#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_get(list *buffer, uint64_t index,
                                                list_element *out) {
    if (NULL == buffer || NULL == out) {
        return EUNDEFINEDBUFFER;
    }
    
    if (index >= buffer->capacity) {
        return EUNDEFINEDBUFFER;
    }
    list_element *buffer_element = buffer->elements + index;

    out->data = buffer_element->data;
    out->metadata = buffer_element->metadata;
    out->size = buffer_element->size;
    out->type = buffer_element->type;

    return PASS;
}