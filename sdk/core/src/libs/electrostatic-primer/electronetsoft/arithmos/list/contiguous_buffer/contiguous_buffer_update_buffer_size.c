#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

/**
 * Dispatched by the API callers callbacks when a "resize" command
 * is executed to continue operations safely.
 *
 * @param buffer the data buffer of interest
 * @param caller the caller address
 * @return PASS to indicate a pass code, otherwise a failure code
 */
status_code contiguous_buffer_update_buffer_size(list *buffer, uint64_t old_capacity, void *caller) {
    if (rvalue(buffer) == NULL || rvalue(caller) == NULL) {
        return EUNDEFINEDBUFFER;
    }

    if (old_capacity == buffer->capacity) {
        return PASS;
    }

    buffer->elements = realloc(buffer->elements, 
        (size_t) (buffer->capacity) * sizeof(list_element));

    if (NULL == buffer->elements) {
        return EBUFFERTURNCATION;
    }

    if (0 != old_capacity && (&list_remove_by_index) != caller) {
        memset(buffer->elements + old_capacity, 0,
        (buffer->capacity - old_capacity) * sizeof(list_element));
    }

    return PASS;
}
