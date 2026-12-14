#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_deallocate_internals(list *buffer) {
    if (NULL == buffer ||
        NULL == buffer->elements) {
        return EUNDEFINEDBUFFER;
    }

    free(buffer->elements);
    buffer->elements = NULL;
    
    return PASS;
}