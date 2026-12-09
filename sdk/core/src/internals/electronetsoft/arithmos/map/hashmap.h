#ifndef _HASH_MAP_H_
#define _HASH_MAP_H_

#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/map.h>

#ifdef __cplusplus
extern "C" {
#endif

status_code hashmap_remove_all(map *,
                            typed_pointer *, uint64_t);
status_code hashmap_remove(map *, typed_pointer);
status_code hashmap_remove_by_hash(map *hashmap, hash_component hasher);
status_code hashmap_iterator(map *,
                             status_code (*callback)(map *, map_element *));
status_code hashmap_insert_all(map *,
                            map_element *, 
                            uint64_t);
status_code hashmap_insert(map *,
                          map_element *);
status_code hashmap_rehash(map *, uint64_t);
status_code hashmap_get_lambda_factor(map *, float *);
status_code hashmap_contains_all(map *,
                                 typed_pointer *, uint64_t);
status_code hashmap_contains(map *, typed_pointer);
status_code hashmap_get(map *,
                        typed_pointer,
                        map_element *);
status_code hashmap_get_raw(map *,
                            typed_pointer,
                            map_element *);
status_code hashmap_allocate_internals(map *, collision_scheme);
status_code hashmap_deallocate_internals(map *);

#ifdef __cplusplus
};
#endif
#endif