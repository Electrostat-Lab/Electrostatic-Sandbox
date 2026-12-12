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

status_code hashmap_contains_all(map *hashmap,
                                 typed_pointer *keys, uint64_t n_keys) {
    // preprocessing automata -- Input Validation
    if (NULL == hashmap || NULL == hashmap->adt || NULL == keys ||
        0 == hashmap->adt->capacity || 0 == n_keys) {
        return EUNDEFINEDBUFFER;
    }

    status_code __code;

    for (uint64_t i = 0; i < n_keys; i++) {
        __code = hashmap_contains(hashmap, keys[i]);
        if (PASS != __code) {
            return __code;
        }
    }

    return PASS;
}