#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_get_start_address(list *buffer, list_element **address) {
    if (NULL == buffer || NULL == address) {
        return EUNDEFINEDBUFFER;
    }
    *address = buffer->elements_memory.start_address;
    return PASS;
}