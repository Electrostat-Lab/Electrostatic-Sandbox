#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code list_remove_by_element(list *buffer, list_element *element) {
    if (NULL == buffer || NULL == element) {
        return EUNDEFINEDBUFFER;
    }
    
    if (CONTIGUOUS_BUFFER == buffer->type) {
        return contiguous_buffer_remove_by_element(buffer, element); 
    }

    // other ADT implementations here
    
    #ifndef _ELECTRO_MIO
        if (LINKED_BUFFER == buffer->type) {
            
        }
    #endif

    return PASS;
}