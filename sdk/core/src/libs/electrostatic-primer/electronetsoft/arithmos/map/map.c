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

    (*buffer)->operations = calloc(1, sizeof(map_operations));
    if (NULL == (*buffer)->operations) {
        free(*buffer);
        *buffer = NULL;
        return EUNDEFINEDBUFFER;
    }

    (*buffer)->processors = calloc(1, sizeof(map_processors));
    if (NULL == (*buffer)->processors) {
        free((*buffer)->operations);
        (*buffer)->operations = NULL;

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

        free((*buffer)->operations);
        (*buffer)->operations = NULL;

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

    free((*buffer)->operations);
    (*buffer)->operations = NULL;

    free((*buffer)->processors);
    (*buffer)->processors = NULL;
    
    free(*buffer);
    *buffer = NULL;

    return __code;
}

status_code map_initialize(map *m) {
    if (NULL == m || NULL == m->operations || 
        NULL == m->adt || NULL == m->adt->elements) {
        return EUNDEFINEDBUFFER;
    }

    status_code __code = EINCOMPATTYPE;

    if (m->type == MAP_TYPE_HASHMAP) {
        __code = hashmap_initialize(m);
    } else if (m->type == MAP_TYPE_TREEMAP) {
        // NOT IMPLEMENTED YET!
    } else {
        return __code;
    }

    if (PASS != __code) {
        map_deallocate(&m);
    }

    return __code;
}

status_code map_get_adt(map *m, const list **buffer) {
    if (NULL == m || NULL == m->adt || NULL == m->adt->elements
            || NULL == buffer) {
        return EUNDEFINEDBUFFER;
    }

    if (0 == m->adt->capacity) {
        return EBUFFERTURNCATION;
    }

    *buffer = m->adt;

    return PASS;
}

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

status_code map_set_operations(map *m, map_operations *operations) {
    if (NULL == m || NULL == m->adt 
        || NULL == m->adt->elements) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == m->operations || NULL == operations) {
        return EUNDEFINEDBUFFER;
    }

    m->operations = operations;

    return PASS;
}

status_code map_set_processors(map *m, map_processors *processors) {
    if (NULL == m || NULL == m->adt 
        || NULL == m->adt->elements) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == m->processors || NULL == processors) {
        return EUNDEFINEDBUFFER;
    }

    m->processors = processors;

    return PASS;
}

status_code map_get_operations(map *m, map_operations **operations) {
    if (NULL == m || NULL == m->adt 
        || NULL == m->adt->elements) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == m->operations || NULL == operations) {
        return EUNDEFINEDBUFFER;
    }

    *operations = m->operations;

    return PASS;
}

status_code map_get_processors(map *m, map_processors **processors) {
    if (NULL == m || NULL == m->adt 
        || NULL == m->adt->elements) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == m->processors || NULL == processors) {
        return EUNDEFINEDBUFFER;
    }

    *processors = m->processors;
    
    return PASS;
}

status_code map_get_collision_scheme(map *m, collision_scheme *col_scheme) {
    if (NULL == m || NULL == m->adt 
        || NULL == m->adt->elements) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == col_scheme) {
        return EUNDEFINEDBUFFER;
    }

    if (m->col_scheme != m->adt->col_scheme) {
        return EINCOMPATTYPE;
    }

    *col_scheme = m->col_scheme;

    return PASS;
}

status_code map_get_count(map *m, uint64_t *count) {
    if (NULL == m || NULL == m->adt 
        || NULL == m->adt->elements) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == count) {
        return EUNDEFINEDBUFFER;
    }

    *count = m->count;

    return PASS;
}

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

status_code map_get_hashkey(map *m, uint64_t *hashkey) {
    return PASS;
}

status_code map_get_memory_buffer(map *m, memory_partition *elements_memory) {
    if (NULL == m || NULL == m->adt 
        || NULL == m->adt->elements) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == elements_memory) {
        return EUNDEFINEDBUFFER;
    }

    *elements_memory = m->adt->elements_memory;

    return PASS;
}

status_code map_get_type(map *m, map_type *type) {
    if (NULL == m || NULL == m->adt 
        || NULL == m->adt->elements) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == type) {
        return EUNDEFINEDBUFFER;
    }

    if (MAP_TYPE_HASHMAP != m->type && 
            MAP_TYPE_TREEMAP != m->type) {
        return EINCOMPATTYPE;
    }

    *type = m->type;

    return PASS;
}

status_code map_get_count_address(map *buffer, const uint64_t **count) {
    if (NULL == buffer || NULL == buffer->adt 
        || NULL == buffer->adt->elements) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == count) {
        return EUNDEFINEDBUFFER;
    }

    *count = &(buffer->count);

    return PASS;
}

status_code map_get_capacity_address(map *buffer, const uint64_t **capacity) {
    if (NULL == buffer || NULL == buffer->adt 
        || NULL == buffer->adt->elements) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == capacity) {
        return EUNDEFINEDBUFFER;
    }

    *capacity = &(buffer->adt->capacity);

    return PASS;
}

status_code map_get_hashkey_address(map *buffer, const uint64_t **hashkey) {
    return PASS;
}

status_code map_get_memory_buffer_address(map *buffer, const memory_partition **elements_memory) {
    if (NULL == buffer || NULL == buffer->adt 
        || NULL == buffer->adt->elements) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == elements_memory) {
        return EUNDEFINEDBUFFER;
    }

    *elements_memory = &(buffer->adt->elements_memory);

    return PASS;
}
