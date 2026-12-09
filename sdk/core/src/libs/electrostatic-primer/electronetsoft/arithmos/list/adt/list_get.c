#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code list_get(list *buffer, uint64_t index, 
                        list_element *out) {
    if (NULL == buffer || NULL == out) {
        return EUNDEFINEDBUFFER;
    }

    if (CONTIGUOUS_BUFFER == buffer->type) {
        return contiguous_buffer_get(buffer, index, out);
    }

    // other ADT implementations here
    
    #ifndef _ELECTRO_MIO
        if (LINKED_BUFFER == buffer->type) {
            
        }
    #endif

    return PASS;
}