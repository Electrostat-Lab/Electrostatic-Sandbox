#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_remove_by_index(list *buffer, uint64_t index) {
    if (NULL == buffer || NULL == buffer->elements) {
        return EUNDEFINEDBUFFER;
    }
    
    if (0 == buffer->capacity || index >= buffer->capacity) {
        // index out of boundaries
        return EBUFFERTURNCATION;
    }
    
    status_code __code = list_unsafe_leftshift_items_by_one(buffer, index);
    if (PASS != __code) {
        return __code;
    }

    // update the index
    buffer->position -= 1;
    
    __code = list_shrink_capacity(buffer, &list_remove_by_index);
    if (PASS != __code && INVALID_OP != __code) {
        return __code;
    }
    
    return contiguous_buffer_memory_update(buffer);
}