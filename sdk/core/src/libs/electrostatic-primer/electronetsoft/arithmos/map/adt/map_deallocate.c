#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/map.h>
#include <electronetsoft/arithmos/map/hashmap.h>
#include <electronetsoft/arithmos/map/map_companion.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

status_code map_deallocate(map **buffer) {
    if (NULL == buffer) {
        return EUNDEFINEDBUFFER;
    }
    if (NULL == *buffer || NULL == (*buffer)->adt) {
        return EUNDEFINEDBUFFER;
    }

    status_code __code = EINCOMPATTYPE;

    if ((*buffer)->type == MAP_TYPE_HASHMAP) {
        __code = hashmap_deallocate_internals(*buffer);
    } else if ((*buffer)->type == MAP_TYPE_TREEMAP) {
        // NOT IMPLEMENTED YET!
    } else {
        return __code;
    }

    free((*buffer)->processors);
    (*buffer)->processors = NULL;
    
    free(*buffer);
    *buffer = NULL;

    return __code;
}