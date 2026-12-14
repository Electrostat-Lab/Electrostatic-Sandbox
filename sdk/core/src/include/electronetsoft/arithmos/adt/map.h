#ifndef _MAP_H_
#define _MAP_H_

#include "electronetsoft/util/types.h"
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
#include <electronetsoft/arithmos/adt/list.h>

#ifdef __cplusplus
extern "C" {
#endif

struct map_element {
    typed_pointer key;
    list_element value;
};

struct map_processors {
    status_code (*on_initialization)(map *);
    status_code (*on_deallocation)(map *);
    status_code (*on_insertion)(map *, map_element *, uint64_t);
    status_code (*on_rehash_dispatch)(map *, list_element *);
    status_code (*on_removal)(map *, list *, uint64_t);
    status_code (*on_collision)(list *,
                                uint64_t,
                                list_element *);
    status_code (*on_collision_resolution)(list *,
                                           uint64_t,
                                           list_element *);
};

status_code map_allocate(map **, map_type, collision_scheme);
status_code map_deallocate(map **);

status_code map_initialize(map **, map_type, 
            collision_scheme, map_element *, uint64_t);

status_code map_get_adt(map *, const list **);

status_code map_insert(map *, map_element *);
status_code map_insert_all(map *, map_element *, uint64_t);
status_code map_remove(map *, typed_pointer);
status_code map_remove_all(map *, typed_pointer *, uint64_t);
status_code map_rehash(map *, uint64_t);
status_code map_contains(map *, typed_pointer);
status_code map_contains_all(map *, typed_pointer *, uint64_t);
status_code map_get(map *, typed_pointer, map_element *);
status_code map_get_raw(map *, typed_pointer, map_element *);
status_code map_get_lambda_factor(map *, float *);
status_code map_iterator(map *, status_code (*callback)(map *, map_element *));

status_code map_set_collision_scheme(map *, collision_scheme);
status_code map_set_processors(map *, map_processors *);

status_code map_get_collision_scheme(map *, collision_scheme *);
status_code map_get_count(map *, uint64_t *);
status_code map_get_capacity(map *, uint64_t *);
status_code map_get_hashkey(map *, uint64_t *);

status_code map_get_count_address(map *, const uint64_t **);
status_code map_get_capacity_address(map *, const uint64_t **);
status_code map_get_hashkey_address(map *, const uint64_t **);

status_code map_get_memory_buffer(map *, memory_partition *);
status_code map_get_memory_buffer_address(map *, const memory_partition **);

status_code map_get_type(map *, map_type *);
status_code map_get_processors(map *, map_processors **);

#ifdef __cplusplus
};
#endif
#endif
