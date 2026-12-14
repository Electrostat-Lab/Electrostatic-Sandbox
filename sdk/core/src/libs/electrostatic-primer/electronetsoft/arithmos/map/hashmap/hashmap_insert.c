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

status_code hashmap_insert(map *hashmap,
                          map_element *element) {
    // preprocessing automata -- Input Validation
    if (NULL == hashmap || NULL == hashmap->adt || NULL == element
                || 0 == hashmap->adt->capacity) {
        return EUNDEFINEDBUFFER;
    }

    if (ELEMENT_MAP_ITEM != element->value.type) {
        return EINCOMPATTYPE;
    }

    // processing automata -- Hashing the key
    uint64_t hash_code = 0;
    hash_component hasher = {
         .key = element->key,
         .user_key = ((uint64_t) INT16_MAX << 8) + 1,
         .hash = &hash_code
    };
    status_code __code = crypto_hashkey_compress64(hasher, hashmap->adt->capacity);
    if (PASS != __code) {
        return __code;
    }

    // processing automata -- Inserting the element using the hashcode
    //                     -- taking care of collision
    hashmap->adt->processors->on_collision = &hashmap_on_collision;

    element->value.size = sizeof(map_element);
    element->value.type = ELEMENT_MAP_ITEM;
    element->value.metadata = element->key;

    __code = list_insert(hashmap->adt, &(element->value), hash_code);

    if (PASS != __code) {
        return __code;
    }

    hashmap->count += 1;

    float lambda_factor = 0.0f;
    __code = hashmap_get_lambda_factor(hashmap, &lambda_factor);
    if (PASS != __code) {
        return __code;
    }

    if (lambda_factor >= 0.75f) {
        // appy resize and rehashing algorithm
        __code = hashmap_rehash(hashmap, hashmap->adt->capacity << 4);
        if (PASS != __code) {
            return __code;
        }
    }
    // otherwise return with no errors!

    if (NULL != hashmap->processors &&
        NULL != hashmap->processors->on_insertion) {
        hashmap->processors->on_insertion(hashmap, element, hash_code);
    }

    return PASS;
}