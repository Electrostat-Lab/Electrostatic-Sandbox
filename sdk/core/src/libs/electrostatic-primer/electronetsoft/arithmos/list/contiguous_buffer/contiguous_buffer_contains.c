#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_contains(list *buffer, list_element *element) {
    if (NULL == buffer || NULL == element) {
        return EUNDEFINEDBUFFER;
    }
    
    // ----- Clock Complexity Analysis ------
    // loop closure Pi(V2) = limit, N(c2) = V2 * E'(I) = limit * (1 + 1)
    // this subroutine complexity rises linearly when the length of the elements increases
    uint64_t output = 0;
    return list_unsafe_get_index_from_element(buffer, element, &output);
}