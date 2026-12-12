#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>

status_code list_unsafe_get_index_from_element(list *buffer, list_element *element, uint64_t *output) {
    if (NULL == buffer || 
            NULL == buffer->elements) {
        return EUNDEFINEDBUFFER;
    }
    if (0 == buffer->capacity || buffer->capacity < buffer->position) {
        return EBUFFERTURNCATION;
    }
    
    uint8_t is_found = 0;
    // determine the index first
    // this adds an f(N) overhead to the total clock complexity
    // use list::capacity to be cohesive with the list_operations::insert(...)
    // functions
    // note that; this is a safe iteration as
    // the data buffer hasn't been dereferenced
    // the data address is being compared numerically!
    for (uint64_t i = 0; i < buffer->capacity; i++) {
        list_element *buffer_element = buffer->elements + i;
        if (buffer_element->type == element->type && 
                rvalue(buffer_element->data) == element->data) {
            *output = i;
            is_found = 1;
            break;
        }
    }
    if (!is_found) {
        return ENOELEMENT;
    }
    return PASS;
}