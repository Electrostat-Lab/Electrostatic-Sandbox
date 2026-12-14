#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>

status_code list_get_collision_scheme(list *buffer, collision_scheme *col_scheme) {
    if (NULL == buffer || NULL == buffer->elements 
            || NULL == col_scheme) {
        return EUNDEFINEDBUFFER;
    }

    *col_scheme = buffer->col_scheme;

    return PASS;
}