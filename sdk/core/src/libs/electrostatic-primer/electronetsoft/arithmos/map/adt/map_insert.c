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

status_code map_get_lambda_factor(map *buffer, float *lambda) {
    // preprocessing automata -- Input Validation
    if (NULL == buffer || NULL == buffer->adt ||
        0 == buffer->adt->capacity) {
        return EUNDEFINEDBUFFER;
    }

    if (MAP_TYPE_HASHMAP == buffer->type) {
        return hashmap_get_lambda_factor(buffer, lambda);
    }

    return EINCOMPATTYPE;
}

status_code map_insert(map *buffer,
                          map_element *element) {
    // preprocessing automata -- Input Validation
    if (NULL == buffer || NULL == buffer->adt || NULL == element
                || 0 == buffer->adt->capacity) {
        return EUNDEFINEDBUFFER;
    }

    if (ELEMENT_MAP_ITEM != element->value.type) {
        return EINCOMPATTYPE;
    }

    if (MAP_TYPE_HASHMAP == buffer->type) {
        return hashmap_insert(buffer, element);
    }

    return EINCOMPATTYPE;
}