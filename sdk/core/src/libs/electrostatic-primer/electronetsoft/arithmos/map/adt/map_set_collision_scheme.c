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

status_code map_set_collision_scheme(map *m, collision_scheme col_scheme) {
    if (ALLOW_DUPLICATES != col_scheme && NO_DUPLICATES != col_scheme) {
        return EINCOMPATTYPE;
    }

    if (NULL == m || NULL == m->adt 
        || NULL == m->adt->elements) {
        return EUNDEFINEDBUFFER;
    }

    m->col_scheme = col_scheme;
    m->adt->col_scheme = col_scheme;

    return PASS;
}