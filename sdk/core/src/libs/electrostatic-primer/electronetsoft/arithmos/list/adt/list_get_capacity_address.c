#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>

// Get a reference (address) to [capacity] field within [struct list]
status_code list_get_capacity_address(list *buffer, const uint64_t **capacity) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == capacity) {
        return EUNDEFINEDBUFFER;
    }

    *capacity = &(buffer->capacity);

    return PASS;
}