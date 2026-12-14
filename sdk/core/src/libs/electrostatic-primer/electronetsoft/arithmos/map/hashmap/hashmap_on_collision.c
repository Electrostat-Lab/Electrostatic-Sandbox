#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/map/hashmap.h>
#include <electronetsoft/arithmos/map/collision_handler.h>
#include <electronetsoft/arithmos/map/map_companion.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/util/number/crypto.h>
#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

status_code hashmap_on_collision(list *buffer,
                                uint64_t index,
                                list_element *element) {

    status_code __code;

    // processing automata -- Allocate a secondary Linked Buffer
    //                     -- if already allocated; insert directly using the index
    if (ELEMENT_LIST == buffer->elements[index].type) {
        list *internal_buffer = buffer->elements[index].data;
        key_element __key = {0};
        // test if the list has the element with the exact key
        // add to the secondary buffer only if it is not present
        // if the element is not present in the buffer; add it
        if (ALLOW_DUPLICATES == buffer->col_scheme ||
                     ENOELEMENT == get_element_by_typed_key(internal_buffer,
                           element->metadata, &__key)) {
            return list_add(internal_buffer, element);
        }
        return list_insert_overwrite(internal_buffer, element, __key.index);
    }

    if (ELEMENT_MAP_ITEM != buffer->elements[index].type) {
        return EINCOMPATTYPE;
    }

    // fetch the item in the mainstream list
    list_element item = {0};
    __code = list_get(buffer, index, &item);
    if (PASS != __code) {
        return __code;
    }

    __code = no_duplicates_handler(buffer, &item, element);
    if (EBUFFER_EXISTS == __code) {
        return __code;
    }

    __code = init_chain(buffer, &item, element, index);

    // examples of dereferencing the data (comments for an illustrative example)
    // fprintf(stderr, "Test Data %s \n",
    //        *((const char **) ((list *) buffer->elements[index]->data)->elements[0]->data));
    // fprintf(stderr, "Test Data %s \n",
    //        *((const char **) ((list *) buffer->elements[index]->data)->elements[1]->data));

    return __code;
}