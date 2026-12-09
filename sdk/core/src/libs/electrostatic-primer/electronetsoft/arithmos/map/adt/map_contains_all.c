#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/map.h>
#include <electronetsoft/arithmos/map/hashmap.h>
#include <electronetsoft/arithmos/map/map_companion.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

status_code map_contains_all(map *buffer, typed_pointer *keys, uint64_t n_keys) {
    if (NULL == buffer || NULL == buffer->adt || NULL == keys ||
        0 == buffer->adt->capacity || 0 == n_keys) {
        return EUNDEFINEDBUFFER;
    }

    if (MAP_TYPE_HASHMAP == buffer->type) {
        return hashmap_contains_all(buffer, keys, n_keys);
    }

    return EINCOMPATTYPE;
}