#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>

status_code list_stretch_capacity(list *buffer, void *caller) {
    if (NULL == buffer || 
            NULL == buffer->elements || 
                NULL == caller) {
        return EUNDEFINEDBUFFER;
    }

    if (caller != &list_add && 
            caller != &list_insert &&
                caller != &list_insert_overwrite &&
                    caller != &list_insert_push) {
        return EINCOMPATTYPE;
    }
    if (0 == buffer->capacity || buffer->capacity < buffer->position) {
        return EBUFFERTURNCATION;
    }

    if (LINKED_BUFFER == buffer->type) {
        // Implement here the linked buffer algorithms for 
        // list stretch capacity
        return EINCOMPATTYPE;
    }

    uint64_t old_capacity = buffer->capacity;

    status_code __code = list_calculate_resize(buffer, 1, 0x02, caller);
    if (PASS != __code) {
        return __code;
    }

    return list_update_buffer_size(buffer, old_capacity, caller);
}