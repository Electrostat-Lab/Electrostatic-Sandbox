#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code list_add(list *buffer, list_element *element) {
    if (NULL == buffer || NULL == element) {
        return EUNDEFINEDBUFFER;
    }
    if (CONTIGUOUS_BUFFER == buffer->type) {
        return contiguous_buffer_add(buffer, element); 
    }

    // other ADT implementations here
    
    #ifndef _ELECTRO_MIO
        if (LINKED_BUFFER == buffer->type) {
            
        }
    #endif
    
    return EINCOMPATTYPE;
}