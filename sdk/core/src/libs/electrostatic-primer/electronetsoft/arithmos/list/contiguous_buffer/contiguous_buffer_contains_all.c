#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_contains_all(list *buffer, list_element *elements, uint64_t n_elements) {
    // you could run this in Pi(V) * E(I) = V * V * (E + E + E ....) which
    // reduces to V^2 or square function
    // or better is Pi(V) * E(I) = V1 * V2 * E'(I)  which decomposes the clock-complexity
    // dependencies 
    
    if (NULL == buffer || NULL == elements) {
        return EUNDEFINEDBUFFER;
    }

    if (n_elements > buffer->capacity || 0 == n_elements) {
        return EBUFFERTURNCATION;
    }
    
    struct {
        uint64_t length;
        uint64_t found;
    } search_progress = {
        .length = 0,
        .found = 0
    };
    
    // ----- Clock Complexity Analysis ------
    // loop closure Pi(V1) = length, N(c1) = V1 * E(I) = V1 * V2 * E'(I) = length * limit * (1 + 1)
    // this complexity rises linearly when the length of the searchables increases
    // and exponentially if both increases
    // ----- Memory Complexity Analysis ------
    // Stack memory might rise by 2x, but it will drop in a glance as this
    // algorithm finishes up! Also, depending on your implementation, if the
    // list_element** component is heap-allocated then higher memory usages may be
    // incurred at this point.
    for (uint64_t i = 0; i < n_elements; i += 1, search_progress.length += 1) {
        
        // ----- Clock Complexity Analysis ------
        // loop closure Pi(V2) = limit, N(c2) = V2 * E'(I) = limit * (1 + 1)
        // this subroutine complexity rises linearly when the length of the elements increases
        for (uint64_t k = 0; k < buffer->capacity; k += 1) {
            if (rvalue(buffer->elements[k].data) == 
                            elements[i].data) {
                search_progress.found += 1;
                break;
            }
        }

        // a greedy mechanism: to ensure breaking the loop
        // premarturely if the list buffer has been exhausted
        // and the found items are less than expected (i.e., item is not found)
        // as by the end of the former loop each time; this must be true:
        // search_progress.found == search_progress.length
        if (search_progress.found < search_progress.length) {
            return ENOELEMENT;
        }
    }
    
    return PASS;
}