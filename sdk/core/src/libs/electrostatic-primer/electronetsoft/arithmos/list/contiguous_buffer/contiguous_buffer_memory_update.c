#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_memory_update(list *buffer) {
    if (NULL == buffer || NULL == buffer->elements) {
        return EUNDEFINEDBUFFER;
    }

    buffer->elements_memory.start_address = buffer->elements;
    buffer->elements_memory.end_address = buffer->elements + (buffer->capacity - 1);

    return PASS;
}