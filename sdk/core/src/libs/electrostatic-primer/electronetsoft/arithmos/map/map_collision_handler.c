#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/map/map_companion.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/map/collision_handler.h>

status_code init_chain(list *buffer, list_element *header,
                                 list_element *next,
                                 uint64_t index) {

    status_code __code;

    list *__separate_chain = NULL;
    __code = list_allocate(&__separate_chain, CONTIGUOUS_BUFFER, 
                            ALLOW_DUPLICATES, (8 << 2) + 1);
    if (PASS != __code) {
        return __code;
    }

    // Processing and Post automata (initialization phase) -- list initialization
    __code = list_initialize(__separate_chain);
    if (PASS != __code) {
        return __code;
    }

    // copy it to the buffer
    __code = __separate_chain->operations->add(__separate_chain, header);
    if (PASS != __code) {
        return __code;
    }

    __code = __separate_chain->operations->add(__separate_chain, next);
    if (PASS != __code) {
        return __code;
    }

    // add the secondary buffer instead
    list_element __chain_element = {
        .data = __separate_chain,
        .metadata = (buffer->elements + index)->metadata,
        .type = ELEMENT_LIST,
        .size = sizeof (list)
    };

    __code = buffer->operations->insert_overwrite(buffer, &__chain_element, index);
    if (PASS != __code) {
        return __code;
    }

    return PASS;
}