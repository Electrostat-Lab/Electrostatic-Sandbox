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

static inline status_code hashmap_on_collision(list *buffer,
                                uint64_t index,
                                list_element *element) {

    status_code __code;

    // processing automata -- Allocate a secondary Linked Buffer
    //                     -- if already allocated; insert directly using the index
    if (ELEMENT_LIST == buffer->elements[index].type) {
        list *internal_buffer = buffer->elements[index].data;
        key_element __key = {0};
        // test if the list has the element with the exact key
        // add to the secondary buffer only if it is not present
        // if the element is not present in the buffer; add it
        if (ALLOW_DUPLICATES == buffer->col_scheme ||
                     ENOELEMENT == get_element_by_typed_key(internal_buffer,
                           element->metadata, &__key)) {
            return list_add(internal_buffer, element);
        }
        return list_insert_overwrite(internal_buffer, element, __key.index);
    }

    if (ELEMENT_MAP_ITEM != buffer->elements[index].type) {
        return EINCOMPATTYPE;
    }

    // fetch the item in the mainstream list
    list_element item = {0};
    __code = list_get(buffer, index, &item);
    if (PASS != __code) {
        return __code;
    }

    __code = no_duplicates_handler(buffer, &item, element);
    if (EBUFFER_EXISTS == __code) {
        return __code;
    }

    __code = init_chain(buffer, &item, element, index);

    // examples of dereferencing the data (comments for an illustrative example)
    // fprintf(stderr, "Test Data %s \n",
    //        *((const char **) ((list *) buffer->elements[index]->data)->elements[0]->data));
    // fprintf(stderr, "Test Data %s \n",
    //        *((const char **) ((list *) buffer->elements[index]->data)->elements[1]->data));

    return __code;
}

status_code hashmap_get_lambda_factor(map *hashmap, float *lambda) {
    // preprocessing automata -- Input Validation
    if (NULL == hashmap || NULL == hashmap->adt ||
        0 == hashmap->adt->capacity) {
        return EUNDEFINEDBUFFER;
    }

    *lambda = (float) hashmap->count / (float) hashmap->adt->capacity;

    return PASS;
}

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