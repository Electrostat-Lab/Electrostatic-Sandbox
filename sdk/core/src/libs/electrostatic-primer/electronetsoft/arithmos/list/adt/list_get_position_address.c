#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>

// Get a reference (address) to [position] field within [struct list]
status_code list_get_position_address(list *buffer, const uint64_t **position) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == position) {
        return EUNDEFINEDBUFFER;
    }

    *position = &(buffer->position);

    return PASS;
}