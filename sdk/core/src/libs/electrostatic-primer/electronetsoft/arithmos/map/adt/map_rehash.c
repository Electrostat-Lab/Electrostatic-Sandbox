#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/map/hashmap.h>
#include <electronetsoft/arithmos/map/collision_handler.h>
#include <electronetsoft/arithmos/map/map_companion.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/util/number/crypto.h>
#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

status_code map_rehash(map *buffer, uint64_t capacity) {
    if (NULL == buffer || NULL == buffer->adt || 0 == buffer->adt->capacity
                || 0 == capacity) {
        return EUNDEFINEDBUFFER;
    }

    if (capacity == buffer->adt->capacity) {
        return INVALID_OP;
    }

    if (MAP_TYPE_HASHMAP == buffer->type) {
        return hashmap_rehash(buffer, capacity);
    }

    return EINCOMPATTYPE;
}