#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/map.h>
#include <electronetsoft/arithmos/map/hashmap.h>
#include <electronetsoft/arithmos/map/map_companion.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

status_code map_get_capacity_address(map *buffer, const uint64_t **capacity) {
    if (NULL == buffer || NULL == buffer->adt 
        || NULL == buffer->adt->elements) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == capacity) {
        return EUNDEFINEDBUFFER;
    }

    *capacity = &(buffer->adt->capacity);

    return PASS;
}