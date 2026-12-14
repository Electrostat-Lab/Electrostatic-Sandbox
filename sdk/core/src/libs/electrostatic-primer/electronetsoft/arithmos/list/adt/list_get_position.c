#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>

// Get value (of type unsigned int64) of [position] field within [struct list]
status_code list_get_position(list *buffer, uint64_t *position) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == position) {
        return EUNDEFINEDBUFFER;
    }

    *position = buffer->position;

    return PASS;
}