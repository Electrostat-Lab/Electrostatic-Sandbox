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

status_code map_allocate(map **buffer, map_type type, collision_scheme col_scheme) {
    if (NULL == buffer) {
        return EUNDEFINEDBUFFER;
    }
    if (NULL != *buffer) {
        return EBUFFER_EXISTS;
    }
    if (MAP_TYPE_HASHMAP != type && MAP_TYPE_TREEMAP != type) {
        return EINCOMPATTYPE;
    }

    *buffer = calloc(1, sizeof(map));
    if (NULL == *buffer) {
        return EUNDEFINEDBUFFER;
    }

    **buffer = (map) {
        .type = type,
        .col_scheme = col_scheme,
    };

    (*buffer)->processors = calloc(1, sizeof(map_processors));
    if (NULL == (*buffer)->processors) {

        free(*buffer);
        *buffer = NULL;
        return EUNDEFINEDBUFFER;
    }

    status_code __code = EUNDEFINEDBUFFER;

    if (MAP_TYPE_HASHMAP == type) {
        __code = hashmap_allocate_internals(*buffer, col_scheme);
    } else if (MAP_TYPE_TREEMAP == type) {
        // NOT IMPLEMENTED YET!
    }

    // postprocessor automata -- failure to allocate internal buffers
    // as an EINCOMPATTYPE or other errors
    if (PASS != __code) {
        free((*buffer)->processors);
        (*buffer)->processors = NULL;

        free(*buffer);
        *buffer = NULL;
    }

    return __code;
}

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