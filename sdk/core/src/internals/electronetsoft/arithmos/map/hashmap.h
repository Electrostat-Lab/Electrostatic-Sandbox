#ifndef _HASH_MAP_H_
#define _HASH_MAP_H_

#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/map.h>

#ifdef __cplusplus
extern "C" {
#endif

status_code hashmap_allocate_internals(map *hashmap, collision_scheme col_scheme);
status_code hashmap_deallocate_internals(map *);
status_code hashmap_initialize(map *);


#ifdef __cplusplus
};
#endif
#endif