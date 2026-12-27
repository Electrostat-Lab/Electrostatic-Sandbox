#ifndef __LIST_COMPANION_H_
#define __LIST_COMPANION_H_

#include <electronetsoft/arithmos/adt/list.h>

#ifdef __cplusplus
extern "C" {
#endif

struct list {
  list_element *elements;
  list_processors *processors;
  list_type type;
  collision_scheme col_scheme;
  memory_partition elements_memory;
  uint64_t position;
  uint64_t capacity;
  uint64_t hash_key;
};

status_code list_stretch_capacity(list *, void *);
status_code list_shrink_capacity(list *, void *);
status_code list_unsafe_leftshift_items_by_one(list *, uint64_t);
status_code list_unsafe_rightshift_items_by_one(list *, uint64_t);
status_code list_unsafe_get_index_from_element(list *, list_element *, uint64_t *);

#ifdef __cplusplus
};
#endif


#endif