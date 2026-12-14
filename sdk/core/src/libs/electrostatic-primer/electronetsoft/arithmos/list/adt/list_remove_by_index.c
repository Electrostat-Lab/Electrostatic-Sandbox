#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code list_remove_by_index(list *buffer, uint64_t index) {
    if (NULL == buffer || NULL == buffer->elements) {
        return EUNDEFINEDBUFFER;
    }
    
    if (0 == buffer->capacity || index >= buffer->capacity) {
        // index out of boundaries
        return EBUFFERTURNCATION;
    }
    
    if (CONTIGUOUS_BUFFER == buffer->type) {
        return contiguous_buffer_remove_by_index(buffer, index); 
    }

    // other ADT implementations here
    
    #ifndef _ELECTRO_MIO
        if (LINKED_BUFFER == buffer->type) {
            
        }
    #endif

    return PASS;
}