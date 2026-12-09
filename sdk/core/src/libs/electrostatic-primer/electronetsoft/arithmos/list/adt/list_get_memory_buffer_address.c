#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>

status_code list_get_memory_buffer_address(list *buffer, 
                const memory_partition **elements_memory) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == elements_memory) {
        return EUNDEFINEDBUFFER;
    }

    *elements_memory = &(buffer->elements_memory);

    return PASS;
}