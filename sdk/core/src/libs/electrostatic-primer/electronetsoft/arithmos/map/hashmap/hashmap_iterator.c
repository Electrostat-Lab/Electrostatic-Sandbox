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

status_code hashmap_iterator(map *hashmap,
                             status_code (*callback)(map *, map_element *)) {
    // preprocessing automata -- Input Validation
    if (NULL == hashmap || NULL == hashmap->adt ||
        NULL == hashmap->adt->elements ||
        0 == hashmap->adt->capacity || NULL == callback) {
        return EUNDEFINEDBUFFER;
    }

    status_code __code;
    list *buffer = hashmap->adt;
    map_element element = {
         .value = NULL,
         .key = NULL
    };
    for (uint64_t i = 0; i < hashmap->adt->capacity; i++) {
        if (ELEMENT_LIST != buffer->elements[i].type && 
                ELEMENT_MAP_ITEM != buffer->elements[i].type) {
            continue;
        }
        if (ELEMENT_LIST == buffer->elements[i].type) {
            list *__buffer = buffer->elements[i].data;
            if (NULL == __buffer->elements) {
                continue;
            }
            for (uint64_t j = 0; j < __buffer->position; j++) {
                element.value = __buffer->elements[j];
                element.key = __buffer->elements[j].metadata;
                __code = callback(hashmap, &element);
                if (PASS != __code) {
                    return __code;
                }
            }
            continue;
        }
        element.value = buffer->elements[i];
        element.key = buffer->elements[i].metadata;
        __code = callback(hashmap, &element);
        if (PASS != __code) {
            return __code;
        }
    }

    return PASS;
}