#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code list_deallocate(list **buffer) {
    if (NULL == buffer || NULL == *buffer || 
        NULL == (*buffer)->elements ||
        NULL == (*buffer)->processors) {
        return EUNDEFINEDBUFFER;
    }

    status_code __code = EINCOMPATTYPE;

    if (CONTIGUOUS_BUFFER == (*buffer)->type) {
        __code = contiguous_buffer_deallocate_internals(*buffer); // Deallocation of [list_element]s buffer
    } else if (LINKED_BUFFER == (*buffer)->type) {
        // NOT IMPLEMENTED YET!
    } else {
        return __code;
    }

    free((*buffer)->processors);
    (*buffer)->processors = NULL;

    free(*buffer);
    *buffer = NULL;

    return __code;
}