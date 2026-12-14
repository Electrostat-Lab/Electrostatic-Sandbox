#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>

status_code list_get_hashkey_address(list *buffer, const uint64_t **hash_key) {
    if (NULL == buffer || NULL == buffer->elements 
        || NULL == hash_key) {
        return EUNDEFINEDBUFFER;
    }

    *hash_key = &(buffer->hash_key);

    return PASS;
}