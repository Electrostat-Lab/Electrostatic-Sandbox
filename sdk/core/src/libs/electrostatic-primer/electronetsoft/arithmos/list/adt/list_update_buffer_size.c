#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code list_update_buffer_size(list *buffer, uint64_t old_capacity, void *caller) {
    if (rvalue(buffer) == NULL || rvalue(caller) == NULL) {
        return EUNDEFINEDBUFFER;
    }

    if (old_capacity == buffer->capacity) {
        return PASS;
    }
    
    if (CONTIGUOUS_BUFFER == buffer->type) {
        return contiguous_buffer_update_buffer_size(buffer, old_capacity, caller); 
    }

    // other ADT implementations here
    
    #ifndef _ELECTRO_MIO
        if (LINKED_BUFFER == buffer->type) {
            
        }
    #endif

    return PASS;
}