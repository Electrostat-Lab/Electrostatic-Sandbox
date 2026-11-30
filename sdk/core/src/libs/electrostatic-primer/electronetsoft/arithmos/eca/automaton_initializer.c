#include "electronetsoft/arithmos/adt/map.h"
#include "electronetsoft/util/types.h"
#include <electronetsoft/arithmos/eca/automata.h>
#include <electronetsoft/arithmos/map/map_companion.h>

static inline status_code __iterator_callback(map *hashmap, map_element *element) {
    element->value = (list_element) {0};
    element->key = (typed_pointer) {0};

    return PASS;
}

status_code automaton_init(automaton *machine) {
    if (NULL == machine) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL != machine->hashmap) {
        return EBUFFER_EXISTS;
    }

    status_code __code = map_allocate(&(machine->hashmap), MAP_TYPE_HASHMAP, NO_DUPLICATES);
    if (PASS != __code) {
        return __code;
    }

    __code = map_initialize(machine->hashmap);
    if (PASS != __code) {
        map_deallocate(&(machine->hashmap));
        return __code;
    }

    // starting Identifiers
    machine->current_state.id =
            (UINT64_MAX << 8) | (UINT64_MAX >> ((sizeof(uint64_t) * 8) - 8));
    machine->current_input.id =
            (UINT64_MAX << 5) | (UINT64_MAX >> ((sizeof(uint64_t) * 8) - 5));


    return PASS;
}

status_code automaton_deinit(automaton *machine) {
    if (NULL == machine || NULL == machine->hashmap) {
        return EUNDEFINEDBUFFER;
    }

    status_code __code;

    __code = machine->hashmap->operations->iterator(machine->hashmap, &__iterator_callback);
    if (PASS != __code) {
        return __code;
    }

    return map_deallocate(&(machine->hashmap));
}