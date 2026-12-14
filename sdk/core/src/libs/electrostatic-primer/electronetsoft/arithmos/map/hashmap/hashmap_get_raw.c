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


status_code hashmap_get_raw(map *hashmap,
                            typed_pointer key,
                            map_element *out) {
    // preprocessing automata -- Input Validation
    if (NULL == hashmap || NULL == hashmap->adt ||
        0 == hashmap->adt->capacity || NULL == out) {
        return EUNDEFINEDBUFFER;
    }

    // processing automata -- Hashing the key
    uint64_t hash_code = 0;
    hash_component hasher = {
            .key = key,
            .user_key = ((uint64_t) INT16_MAX << 8) + 1,
            .hash = &hash_code
    };
    status_code __code = crypto_hashkey_compress64(hasher, hashmap->adt->capacity);
    if (PASS != __code) {
        return __code;
    }

    list_element element = {0};
    __code = list_get(hashmap->adt, hash_code, &element);
    if (PASS != __code) {
        return __code;
    }

    out->key = key;
    out->value = element;

    return PASS;
}