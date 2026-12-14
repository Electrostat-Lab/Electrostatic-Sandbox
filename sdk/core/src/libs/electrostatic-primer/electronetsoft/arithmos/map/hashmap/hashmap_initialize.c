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
#include <stdlib.h>
#include <string.h>

status_code hashmap_initialize(map *hashmap, map_element *elements, uint64_t n_elements) {
    if (NULL == hashmap) {
        return EUNDEFINEDBUFFER;
    }

    if (0 < hashmap->count || 
            (NULL != hashmap->adt && 
                    NULL != hashmap->adt->elements)) {
        return EBUFFER_EXISTS;
    }

    if (NULL == elements || 0 == n_elements) {
        return EUNDEFINEDBUFFER;
    }

    hashmap->adt = calloc(1, sizeof(list));
    if (NULL == hashmap->adt) {
        return EUNDEFINEDBUFFER;
    }

    hashmap->adt->processors = calloc(1, sizeof(list_processors));
    if (NULL == hashmap->adt->processors) {
        free(hashmap->adt);
        hashmap->adt = NULL;
        return EUNDEFINEDBUFFER;
    }

    hashmap->adt->capacity = n_elements << 4;
    hashmap->adt->type = CONTIGUOUS_BUFFER;

    hashmap->adt->elements = calloc(hashmap->adt->capacity, sizeof(list_element));
    if (NULL == hashmap->adt->elements) {
        free(hashmap->adt->processors);
        hashmap->adt->processors = NULL;

        free(hashmap->adt);
        hashmap->adt = NULL;
        return EUNDEFINEDBUFFER;
    }

    hashmap->adt->processors->on_collision = &hashmap_on_collision;

    uint64_t hash_code = 0;
    hash_component hasher = {
         .user_key = ((uint64_t) INT16_MAX << 8) + 1,
         .hash = &hash_code,
    };
    status_code __code = PASS;

    //
    // [Microcontrollers Flash Optimizations]
    // NB: The [hashmap_initialize] has a deterministic predictable behavior
    // regarding rehashing; it prevents rehashing by initialzing 
    // a larger capacity than the requested elements ensuring
    // smaller executable output.
    //

    //
    // [Microcontrollers Flash Optimizations]
    // Therefore, the [hashmap_initialize] should not reference the 
    // [hashmap_insert]; as this will introduce much not needed
    // code into the compilation output.
    //

    // perform a deep copy to the data from [elements] to the [buffer->elements]
    for (uint64_t i = 0; i < n_elements; i++) {
        hasher.key = elements[i].key;
        __code = crypto_hashkey_compress64(hasher, hashmap->adt->capacity);
        if (PASS != __code) {
            goto FAIL_POST_PROCESS;
        }

        elements[i].value.size = sizeof(map_element);
        elements[i].value.metadata = elements[i].key;
        elements[i].value.type = ELEMENT_MAP_ITEM;

        // 
        // NB: the [list_insert] algorithm handles callbacks to
        // the [hashmap_on_collision] algorithm
        // when two hashcodes have collided
        // either of identical keys or not.
        //
        __code = list_insert(hashmap->adt, &(elements[i].value), hash_code);
        if (PASS != __code) {
            goto FAIL_POST_PROCESS;
        }

        hashmap->count += 1;

        if (NULL != hashmap->processors &&
            NULL != hashmap->processors->on_insertion) {
            hashmap->processors->on_insertion(hashmap, elements + i, hash_code);
        }
    }

    //
    // NB: We cannot use memset, as the hashing algorithm is not 
    // intended to reliably producing contiguous calculations
    // that means using memset by the same algorithm
    // as the [contiguous_buffer_initialize] may
    // lead to memory corruption (i.e., setting some user buffers to ZERO).
    //

    FAIL_POST_PROCESS: {
        if (PASS != __code) {
            free(hashmap->adt->elements);
            hashmap->adt->elements = NULL;

            free(hashmap->adt->processors);
            hashmap->adt->processors = NULL;

            free(hashmap->adt);
            hashmap->adt = NULL;
            return __code;
        }
    }
    

    return PASS;
}


