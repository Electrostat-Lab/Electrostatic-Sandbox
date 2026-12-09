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

status_code hashmap_allocate_internals(map *hashmap, collision_scheme col_scheme) {
    if (NULL == hashmap) {
        return EUNDEFINEDBUFFER;
    }

    if (0 < hashmap->count || 
            NULL != hashmap->adt) {
        return EBUFFER_EXISTS;
    }

    status_code __code = list_allocate(&(hashmap->adt), CONTIGUOUS_BUFFER, col_scheme, 
                                    (1024 << 2) + 1);
    if (PASS != __code) {
        return __code;
    }

    hashmap->adt->col_scheme = col_scheme;
    return PASS;
}

status_code hashmap_deallocate_internals(map *hashmap) {
    if (NULL == hashmap || NULL == hashmap->adt) {
        return EUNDEFINEDBUFFER;
    }

    if (0 == hashmap->count || 0 == hashmap->adt->capacity) {
        return EBUFFERTURNCATION;
    }

    if (NULL != hashmap->processors &&
        NULL != hashmap->processors->on_deallocation) {
        hashmap->processors->on_deallocation(hashmap);
    }

    // fetch mainstream buffer
    status_code __code;
    list *buffer = hashmap->adt;
    for (uint64_t i = 0; i < buffer->capacity; i++) {
        if (ELEMENT_LIST != buffer->elements[i].type) {
            continue;
        }
        list *__buffer = buffer->elements[i].data;
        __code = list_deallocate(&__buffer);
        if (PASS != __code) {
            return list_deallocate(&buffer);
        }
    }

    return list_deallocate(&(hashmap->adt));
}