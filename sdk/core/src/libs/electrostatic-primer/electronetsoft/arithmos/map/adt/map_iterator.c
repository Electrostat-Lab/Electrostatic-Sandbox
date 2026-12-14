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

status_code map_iterator(map *buffer,
                             status_code (*callback)(map *, map_element *)) {
    // preprocessing automata -- Input Validation
    if (NULL == buffer || NULL == buffer->adt ||
        NULL == buffer->adt->elements ||
        0 == buffer->adt->capacity || NULL == callback) {
        return EUNDEFINEDBUFFER;
    }

    if (MAP_TYPE_HASHMAP == buffer->type) {
        return hashmap_iterator(buffer, callback);
    }

    return EINCOMPATTYPE;
}