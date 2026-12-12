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

status_code hashmap_get_lambda_factor(map *hashmap, float *lambda) {
    // preprocessing automata -- Input Validation
    if (NULL == hashmap || NULL == hashmap->adt ||
        0 == hashmap->adt->capacity) {
        return EUNDEFINEDBUFFER;
    }

    *lambda = (float) hashmap->count / (float) hashmap->adt->capacity;

    return PASS;
}