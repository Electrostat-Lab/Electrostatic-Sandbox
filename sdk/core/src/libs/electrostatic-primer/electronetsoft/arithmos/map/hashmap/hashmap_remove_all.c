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

status_code hashmap_remove_all(map *hashmap,
                            typed_pointer *keys, uint64_t n_keys) {
    // preprocessing automata -- Input Validation
    if (NULL == hashmap || NULL == hashmap->adt ||
           0 == hashmap->adt->capacity || NULL == keys) {
        return EUNDEFINEDBUFFER;
    }

    if (0 == n_keys) {
        return EBUFFERTURNCATION;
    }

    uint64_t __hash_code = 0;
    hash_component __hasher = {
            .key = {0},
            .user_key = ((uint64_t) INT16_MAX << 8) + 1,
            .hash = &__hash_code
    };
    status_code __code;

    for (uint64_t i = 0; i < n_keys; i++) {
        __hasher.key = keys[i];
        __code = crypto_hashkey_compress64(__hasher, hashmap->adt->capacity);
        if (PASS != __code) {
            return __code;
        }

        if (0 == &(hashmap->adt->elements[__hash_code].metadata.address) ||
            (ELEMENT_MAP_ITEM != hashmap->adt->elements[__hash_code].type) &&
            (ELEMENT_LIST != hashmap->adt->elements[__hash_code].type)) {
            continue;
        }

        __code = hashmap_remove_by_hash(hashmap, __hasher);
        if (PASS != __code) {
            return __code;
        }
    }

    return PASS;
}