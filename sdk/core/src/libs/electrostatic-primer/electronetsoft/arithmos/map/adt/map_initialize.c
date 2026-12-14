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

status_code map_initialize(map **buffer, map_type type, 
                collision_scheme col_scheme, 
                    map_element *elements, uint64_t n_elements) {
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
        __code = hashmap_initialize(*buffer, elements, n_elements);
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
