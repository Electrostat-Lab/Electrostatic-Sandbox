#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code list_get_start_address(list *buffer, list_element **address) {
    if (NULL == buffer || NULL == address) {
        return EUNDEFINEDBUFFER;
    }

    if (CONTIGUOUS_BUFFER == buffer->type) {
        return contiguous_buffer_get_start_address(buffer, address);
    }

    // other ADT implementations here
    
    #ifndef _ELECTRO_MIO
        if (LINKED_BUFFER == buffer->type) {
            
        }
    #endif

    return PASS;
}