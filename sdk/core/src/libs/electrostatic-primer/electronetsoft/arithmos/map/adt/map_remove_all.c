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

status_code map_remove_all(map *buffer,
                            typed_pointer *keys, uint64_t n_keys) {
    // preprocessing automata -- Input Validation
    if (NULL == buffer || NULL == buffer->adt ||
           0 == buffer->adt->capacity || NULL == keys) {
        return EUNDEFINEDBUFFER;
    }

    if (0 == n_keys) {
        return EBUFFERTURNCATION;
    }

    if (MAP_TYPE_HASHMAP == buffer->type) {
        return hashmap_remove_all(buffer, keys, n_keys);
    }

    return EINCOMPATTYPE;
}