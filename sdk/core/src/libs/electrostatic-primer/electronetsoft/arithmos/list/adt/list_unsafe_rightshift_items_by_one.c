#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <stdint.h>

status_code list_unsafe_rightshift_items_by_one(list *buffer, uint64_t end)
{
    if (NULL == buffer || NULL == buffer->elements) 
    {
        return EUNDEFINEDBUFFER;
    }
    if (0 == buffer->capacity || buffer->capacity < buffer->position) 
    {
        return EBUFFERTURNCATION;
    }

    if (LINKED_BUFFER == buffer->type) 
    {
        // Implement here the linked buffer algorithms
        return EINCOMPATTYPE;
    }

    uint64_t size = buffer->position;
    list_element *elements = buffer->elements; // address of first list_element

    // you cannot do elements shifting 
    // if the index of the element 
    // is between the list::position
    // and the list::capacity
    if (end >= buffer->position) {
        elements[end] = (list_element) {0};
        return PASS;
    }

    // the algorithm defaults the 
    // iteration length (size) to the list::capacity
    // in case the distance between the position count and 
    // the requested index is larger than
    // that of the buffer->capacity
    if (buffer->capacity - end < buffer->position - end) {
        size = buffer->capacity;
    }

    for (uint64_t i = size - 1; i >= end; i--)
    {
        elements[i + 1] = elements[i]; // deep copy
        elements[i] = (list_element){0};
    }

    return PASS;
}