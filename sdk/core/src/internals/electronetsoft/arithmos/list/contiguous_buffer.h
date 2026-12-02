#ifndef _ARRAY_LIST_H
#define _ARRAY_LIST_H

#include <electronetsoft/arithmos/adt/list.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

status_code contiguous_buffer_allocate_internals(list *);
status_code contiguous_buffer_deallocate_internals(list *);
status_code contiguous_buffer_initialize(list *);

#ifdef __cplusplus
};
#endif

#endif