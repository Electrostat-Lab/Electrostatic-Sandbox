#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code list_compare(list *buffer, list_element *element) {
    if (NULL == buffer || NULL == element || 0 == buffer->capacity) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == element->compare) {
        return UNEXPECTED_ERROR;
    }

    if (CONTIGUOUS_BUFFER == buffer->type) {
        return contiguous_buffer_compare(buffer, element); 
    }

    // other ADT implementations here
    
    #ifndef _ELECTRO_MIO
        if (LINKED_BUFFER == buffer->type) {
            
        }
    #endif
    
    return EINCOMPATTYPE;
}
