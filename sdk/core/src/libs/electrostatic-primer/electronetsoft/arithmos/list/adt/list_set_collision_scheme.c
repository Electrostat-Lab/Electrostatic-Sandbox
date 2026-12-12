#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>
#include <electronetsoft/arithmos/adt/list.h>

status_code list_set_collision_scheme(list *buffer, collision_scheme col_scheme) {
    if (NULL == buffer || NULL == buffer->elements) {
        return EUNDEFINEDBUFFER;
    }

    if (ALLOW_DUPLICATES != col_scheme && NO_DUPLICATES != col_scheme) {
        return EINCOMPATTYPE;
    }

    buffer->col_scheme = col_scheme;

    return PASS;
}