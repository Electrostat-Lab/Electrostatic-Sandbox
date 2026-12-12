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

status_code hashmap_allocate_internals(map *hashmap) {
    if (NULL == hashmap) {
        return EUNDEFINEDBUFFER;
    }

    if (0 < hashmap->count || 
            NULL != hashmap->adt) {
        return EBUFFER_EXISTS;
    }

    return list_allocate(&(hashmap->adt), CONTIGUOUS_BUFFER, hashmap->col_scheme, 
                                    (1024 << 2) + 1);
}