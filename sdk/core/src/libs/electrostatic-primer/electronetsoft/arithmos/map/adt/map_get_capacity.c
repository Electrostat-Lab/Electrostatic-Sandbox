#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/map.h>
#include <electronetsoft/arithmos/map/hashmap.h>
#include <electronetsoft/arithmos/map/map_companion.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

status_code map_get_capacity(map *m, uint64_t *capacity) {
    if (NULL == m || NULL == m->adt 
        || NULL == m->adt->elements) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == capacity) {
        return EUNDEFINEDBUFFER;
    }

    *capacity = m->adt->capacity;

    return PASS;
}