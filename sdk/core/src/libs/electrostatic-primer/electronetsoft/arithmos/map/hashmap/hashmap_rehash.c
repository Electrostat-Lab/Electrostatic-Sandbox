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

status_code hashmap_rehash(map *hashmap, uint64_t capacity) {
    if (NULL == hashmap || NULL == hashmap->adt || 0 == hashmap->adt->capacity
                || 0 == capacity) {
        return EUNDEFINEDBUFFER;
    }

    if (capacity == hashmap->adt->capacity) {
        return INVALID_OP;
    }

    list *buffer = hashmap->adt;
    list *new_buffer = NULL;

    status_code __code = list_allocate(&new_buffer, CONTIGUOUS_BUFFER, 
                            hashmap->col_scheme, capacity);
    if (PASS != __code) {
        return __code;
    }

    // Processing and Post automata (initialization phase) -- list initialization

    new_buffer->col_scheme = buffer->col_scheme;
    new_buffer->processors->on_collision = &hashmap_on_collision;

    uint64_t hashcode;
    hash_component hasher = {
          .hash = &hashcode,
          .user_key = ((uint64_t) INT16_MAX << 8) + 1
    };

    for (uint64_t i = 0; i < buffer->capacity; i++) {
        if (ELEMENT_LIST == buffer->elements[i].type) {
            list *internal_buffer = buffer->elements[i].data;
            if (NULL == internal_buffer->elements) {
                continue;
            }
            // use position to track the elements
            // not the capactiy; as the inner chains use
            // contiguous_buffer_add which respects the
            // position
            for (uint64_t j = 0; j < internal_buffer->position; j++) {
                // rehash the key
                hasher.key = internal_buffer->elements[j].metadata;
                __code = crypto_hashkey_compress64(hasher, capacity);
                if (PASS != __code) {
                    break;
                }
                
                // reinsert it with the new hash into the new buffer handling the collision again!
                __code = list_insert(new_buffer, (internal_buffer->elements + j), *hasher.hash);
                if (PASS != __code) {
                    break;
                }
            }
            continue;
        }

        if (ELEMENT_MAP_ITEM == buffer->elements[i].type) {
            // rehash the key
            hasher.key = buffer->elements[i].metadata;
            __code = crypto_hashkey_compress64(hasher, capacity);
            if (PASS != __code) {
                break;
            }

            // deep/physical copy of the data from the
            // old memory to the newly allocated buffer
            // reinsert it
            __code = list_insert(new_buffer, (buffer->elements + i), *hasher.hash);
            if (PASS != __code) {
                break;
            }
        }
    }

    // post-processing automata -- re-invalidate the internal buffer
    __code = hashmap_deallocate_internals(hashmap);
    if (PASS != __code) {
        return __code;
    }
    hashmap->adt = new_buffer;

    if (NULL != hashmap->processors &&
        NULL != hashmap->processors->on_rehash_dispatch) {
        hashmap->processors->on_rehash_dispatch(hashmap, buffer->elements);
    }

    return PASS;
}
