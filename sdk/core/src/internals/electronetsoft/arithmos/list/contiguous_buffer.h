#ifndef _ARRAY_LIST_H
#define _ARRAY_LIST_H

#include "electronetsoft/util/types.h"
#include <electronetsoft/arithmos/adt/list.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

status_code contiguous_buffer_update_buffer_size(list *buffer, uint64_t old_capacity, void *caller);
status_code contiguous_buffer_remove_by_index(list *buffer, uint64_t index);
status_code contiguous_buffer_remove_by_element(list *buffer, list_element *element);
status_code contiguous_buffer_remove_all(list *buffer, list_element *elements, uint64_t n_elements);
status_code contiguous_buffer_iterator(list *buffer,
                                    iterator_info info,
                                    status_code (*callback)(list *, iterator_info, list_element *));
status_code contiguous_buffer_insert(list *buffer,
                                 list_element *element,
                                 uint64_t index);
status_code contiguous_buffer_insert_push(list *buffer,
                                         list_element *element, 
                                         uint64_t index);
status_code contiguous_buffer_insert_overwrite(list *buffer,
                                           list_element *element,
                                           uint64_t index);
status_code contiguous_buffer_indexof(list *buffer, list_element *element, uint64_t *index);
status_code contiguous_buffer_get(list *buffer, uint64_t index,
                                                list_element *out);
status_code contiguous_buffer_get_start_address(list *buffer, list_element **address);
status_code contiguous_buffer_get_end_address(list *buffer, list_element **address);
status_code contiguous_buffer_contains(list *buffer, list_element *element);
status_code contiguous_buffer_contains_all(list *buffer, list_element *elements, uint64_t size);
status_code contiguous_buffer_compare(list *buffer, list_element *element);
status_code contiguous_buffer_calculate_resize(list *, uint64_t, 
                            uint16_t, void *);
status_code contiguous_buffer_add(list *, list_element *);
status_code contiguous_buffer_add_all(list *, list_element *, uint64_t);
status_code contiguous_buffer_memory_update(list *);

status_code contiguous_buffer_allocate_internals(list *);
status_code contiguous_buffer_deallocate_internals(list *);
status_code contiguous_buffer_initialize(list *, list_element *, uint64_t);

#ifdef __cplusplus
};
#endif

#endif