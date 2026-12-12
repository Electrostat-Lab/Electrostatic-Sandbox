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

status_code map_get(map *buffer, typed_pointer key, map_element *out) {
    if (NULL == buffer || NULL == buffer->adt ||
        0 == buffer->adt->capacity || NULL == out) {
        return EUNDEFINEDBUFFER;
    }

    if (MAP_TYPE_HASHMAP == buffer->type) {
        return hashmap_get(buffer, key, out);
    }

    return EINCOMPATTYPE;
}