#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_remove_by_element(list *buffer, list_element *element) {
    // pre-processing automata -- Input Validation
    if (NULL == buffer || NULL == element) {
        return EUNDEFINEDBUFFER;
    }

    // pre-processing automata -- Retrieve the index of the element
    uint64_t index = 0;
    status_code __code = list_unsafe_get_index_from_element(buffer, element, &index);

    // pre-processing automata -- Premature return upon failure
    if (PASS != __code) {
        // element not found
        return __code;
    }

    return contiguous_buffer_remove_by_index(buffer, index);
}