#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code list_iterator(list *buffer, iterator_info info,
        status_code (*callback)(list *, iterator_info, list_element *)) {
    if (rvalue(buffer) == NULL || rvalue(callback) == NULL) {
        return EUNDEFINEDBUFFER;
    }
    if (info.length > buffer->capacity) {
        return EBUFFERTURNCATION;
    }
    if (info.index >= info.length) {
        return EBUFFERTURNCATION;
    }
    
    if (CONTIGUOUS_BUFFER == buffer->type) {
        return contiguous_buffer_iterator(buffer, info, callback); 
    }

    // other ADT implementations here
    
    #ifndef _ELECTRO_MIO
        if (LINKED_BUFFER == buffer->type) {
            
        }
    #endif

    return PASS;
}