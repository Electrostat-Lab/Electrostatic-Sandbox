#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_indexof(list *buffer, list_element *element, uint64_t *index) {
    if (NULL == buffer ||
            NULL == index || NULL == element) {
        return EUNDEFINEDBUFFER;
    }
    
    for (uint64_t i = 0; i < buffer->position; i++) {
        list_element *buffer_element = buffer->elements + i;
        if (rvalue(buffer_element->data) == element->data) {
            *index = i;
            return PASS;
        }
    }
    
    return ENOELEMENT;
}
