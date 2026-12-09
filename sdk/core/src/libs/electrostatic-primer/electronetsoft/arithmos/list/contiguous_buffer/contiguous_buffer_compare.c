#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_compare(list *buffer, list_element *element) {
    if (NULL == buffer || NULL == element || 0 == buffer->capacity) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == element->compare) {
        return UNEXPECTED_ERROR;
    }

    for (uint64_t i = 0; i < buffer->capacity; i += 1) {
        list_element *buffer_element = buffer->elements + i;
        if (PASS != element->compare(element, buffer_element)) {
            continue;
        }
        return PASS;
    }

    return ENOELEMENT;
}