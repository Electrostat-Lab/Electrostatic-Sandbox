#include "electronetsoft/arithmos/adt/list.h"
#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/map/map_companion.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <stdio.h>

status_code get_element_by_str_key(list *buffer,
                                    const char *__key0,
                                    key_element *__out) {
    typed_pointer __key1 = {0};
    status_code __code;

    for (uint64_t i = 0; i < buffer->position; i += 1) {
        __key1 = buffer->elements[i].metadata;
        if (strcmp(__key0, __key1.address.str) != 0) {
            __code = ENOELEMENT;
            continue;
        }

        __code = PASS;

        if (NULL != __out) {
            __out->index = i;
            __out->value = *(buffer->elements + i);
        }
        break;
    }
    return __code;
}

status_code get_element_by_long_key(list *buffer, uint64_t *key,
                                                  key_element *__out) {
    typed_pointer __key1 = {0};
    status_code __code;

    for (uint64_t i = 0; i < buffer->position; i += 1) {
        __key1 = buffer->elements[i].metadata;
        if (*__key1.address.id != *key) {
            __code = ENOELEMENT;
            continue;
        }
        __code = PASS;

        if (NULL != __out) {
            __out->index = i;
            __out->value = *(buffer->elements + i);
        }
        break;
    }
    return __code;
}

status_code get_element_by_typed_key(list *buffer, typed_pointer key,
                                                   key_element *out) {
    if (TYPE_STR == key.type) {
        return get_element_by_str_key(buffer,
                (const char *) key.address.str, out);
    } else if (TYPE_ID == key.type) {
        return get_element_by_long_key(buffer,
                                key.address.id, out);
    } else {
        return EINCOMPATTYPE;
    }
    
    return PASS;
}