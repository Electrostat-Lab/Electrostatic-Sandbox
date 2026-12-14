#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code list_remove_all(list *buffer, list_element *elements, uint64_t n_elements) {
    if (NULL == buffer || NULL == elements) {
        return EUNDEFINEDBUFFER;
    }

    if (0 == n_elements) {
        return EBUFFERTURNCATION;
    }
    
    if (CONTIGUOUS_BUFFER == buffer->type) {
        return contiguous_buffer_remove_all(buffer, elements, n_elements); 
    }

    // other ADT implementations here
    
    #ifndef _ELECTRO_MIO
        if (LINKED_BUFFER == buffer->type) {
            
        }
    #endif

    return PASS;
}