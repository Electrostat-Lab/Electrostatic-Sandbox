#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_remove_all(list *buffer, list_element *elements, uint64_t n_elements) {
    if (NULL == buffer || NULL == elements) {
        return EUNDEFINEDBUFFER;
    }

    if (0 == n_elements) {
        return EBUFFERTURNCATION;
    }
    
    status_code __code;

    for (uint64_t i = 0; i < n_elements; i += 1) {
        __code = contiguous_buffer_remove_by_element(buffer, elements + i);
        if (PASS != __code) {
            return __code; // terminate with failure
        }
    }
    return PASS; // success
}