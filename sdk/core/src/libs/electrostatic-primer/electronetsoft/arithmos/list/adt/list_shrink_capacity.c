#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>

status_code list_shrink_capacity(list *buffer, void *caller) {
    if (NULL == buffer || 
            NULL == buffer->elements || 
                NULL == caller) {
        return EUNDEFINEDBUFFER;
    }
    if (caller != &list_remove_by_index && 
            caller != &list_remove_by_element) {
        return EINCOMPATTYPE;
    }
    if (0 == buffer->capacity || buffer->capacity < buffer->position) {
        return EBUFFERTURNCATION;
    }
    if (LINKED_BUFFER == buffer->type) {
        // Implement here the linked buffer algorithms for 
        // list shrink capacity
        return EINCOMPATTYPE;
    }
    // [shrink the buffer] algorithm
    // in case the [list::capacity] is far away from the 
    // [list::position] and there are no valid
    // elements in-between; otherwise
    // if valid elements are found; obtain the 
    // index of the last valid element and use it
    if (buffer->capacity - buffer->position < (1024 << 2) + 1) {
        return PASS;
    }
    uint64_t last_index = buffer->position;
    uint64_t old_capacity = buffer->capacity;
    // calculate the last_index that reveals 
    // a valid item (i.e., data != NULL)
    // based on the linear buffer from
    // [list::position] and [list::capacity]
    for (uint64_t i = buffer->position; i < buffer->capacity; i++) {
        if (NULL == buffer->elements[i].data) {
            continue;
        }
        last_index = i;
    }

    status_code __code = list_calculate_resize(buffer, last_index, 0x02, caller);
    if (PASS != __code) {
        return __code;
    }

    return list_update_buffer_size(buffer, old_capacity, caller);
}