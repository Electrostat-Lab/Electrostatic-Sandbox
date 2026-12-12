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

status_code map_remove(map *buffer, typed_pointer key) {
    // preprocessing automata -- Input Validation
    if (NULL == buffer || NULL == buffer->adt ||
         0 == buffer->adt->capacity) {
        return EUNDEFINEDBUFFER;
    }

    if (MAP_TYPE_HASHMAP == buffer->type) {
        return hashmap_remove(buffer, key);
    }

    return EINCOMPATTYPE;
}