#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_calculate_resize(list *buffer, uint64_t start, 
                            uint16_t shift_exponent, void *caller) {
    if (NULL == buffer || 
            NULL == caller) {
        return EUNDEFINEDBUFFER;
    }
    if (caller == &list_add || 
            caller == &list_insert || 
                caller == &list_insert_overwrite ||
                    caller == &list_insert_push) {
        buffer->capacity = start + (buffer->capacity << shift_exponent);
    } else if (caller == &list_remove_by_index || 
                    caller == &list_remove_by_element) {
        buffer->capacity = start + (buffer->capacity >> shift_exponent);    
    }

    return PASS;
}
