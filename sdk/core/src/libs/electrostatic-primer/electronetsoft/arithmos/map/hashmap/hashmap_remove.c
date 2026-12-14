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

status_code hashmap_remove_by_hash(map *hashmap, hash_component hasher) {
    // preprocessing automata -- Input Validation
    if (NULL == hashmap || NULL == hashmap->adt ||
            NULL == hasher.hash ||
                0 == hashmap->adt->capacity) {
        return EUNDEFINEDBUFFER;
    }

    // processing automata -- Hashing the key

    status_code __code;
    list_element *buffer_element = hashmap->adt->elements + *(hasher.hash);

    if (ELEMENT_LIST == buffer_element->type) {
        list *buffer = buffer_element->data;
        if (0 == buffer->position) {
            free(buffer->elements);
            free(buffer);
            
            goto RESET;
        }
        key_element __key_element = {
                .value = {0},
                .index = 0
        };
        __code = get_element_by_typed_key(buffer,
                                    hasher.key,
                                    &__key_element);
        if (PASS != __code) {
            return __code;
        }

        __code = list_remove_by_index(buffer, __key_element.index);
        if (PASS != __code) {
            return __code;
        }

        goto POSTPROCESSOR;
    }

    RESET: {
        *buffer_element = (list_element) {0};
        hashmap->count -= 1;
    }

    POSTPROCESSOR: {
        if (NULL != hashmap->processors &&
                NULL != hashmap->processors->on_removal) {
            hashmap->processors->on_removal(hashmap, hashmap->adt, *(hasher.hash));
        }
    }

    return PASS;
}

status_code hashmap_remove(map *hashmap, typed_pointer key) {
    // preprocessing automata -- Input Validation
    if (NULL == hashmap || NULL == hashmap->adt ||
         0 == hashmap->adt->capacity) {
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

    return hashmap_remove_by_hash(hashmap, hasher);
}