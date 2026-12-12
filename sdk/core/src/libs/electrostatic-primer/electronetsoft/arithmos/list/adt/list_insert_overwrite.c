#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code list_insert_overwrite(list *buffer, 
                list_element *element, uint64_t index) {
    if (NULL == buffer || NULL == buffer->elements ||
            NULL == element || 0 == buffer->capacity) {
        return EUNDEFINEDBUFFER;
    }

    if (CONTIGUOUS_BUFFER == buffer->type) {
        return contiguous_buffer_insert_overwrite(buffer, element, index); 
    }

    // other ADT implementations here
    
    #ifndef _ELECTRO_MIO
        if (LINKED_BUFFER == buffer->type) {
            
        }
    #endif

    return PASS;
}