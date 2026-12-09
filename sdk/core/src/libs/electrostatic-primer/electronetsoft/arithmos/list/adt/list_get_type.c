#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>

status_code list_get_type(list *buffer, list_type *type) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == type) {
        return EUNDEFINEDBUFFER;
    }

    *type = buffer->type;

    return PASS;
}