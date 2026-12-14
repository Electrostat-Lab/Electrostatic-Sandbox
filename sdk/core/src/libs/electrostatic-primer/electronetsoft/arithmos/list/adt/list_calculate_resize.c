#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code list_calculate_resize(list *buffer, uint64_t start, 
                            uint16_t shift_exponent, void *caller) {
    if (NULL == buffer || 
            NULL == caller) {
        return EUNDEFINEDBUFFER;
    }
    if (CONTIGUOUS_BUFFER == buffer->type) {
        return contiguous_buffer_calculate_resize(buffer, start, 
            shift_exponent, caller); 
    }

    // other ADT implementations here
    
    #ifndef _ELECTRO_MIO
        if (LINKED_BUFFER == buffer->type) {
            
        }
    #endif
    
    return EINCOMPATTYPE;
}