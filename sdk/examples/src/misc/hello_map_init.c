#include "electronetsoft/util/utilities.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <electronetsoft/arithmos/adt/map.h>
#include <electronetsoft/util/types.h>

#define N_ELEMENTS 80

static inline status_code iterator_callback(map *hashmap, map_element *element) {
    fprintf(stdout, "Iterated element = (%s, %s)\n", element->key.address.str,
            (const char *) element->value.data);
    return PASS;
}

int main() {
    
    map_element elements[N_ELEMENTS] = {
        (map_element) {
            .key = (typed_pointer) {
                .address.str = "InUyddv;L",
                .type = TYPE_STR
            },
            .value = (list_element) {
                .data = "Hello",
            }
        },
        (map_element) {
            .key = (typed_pointer) {
                .address.str = "OKlPsdfjgkla",
                .type = TYPE_STR
            },
            .value = (list_element) {
                .data = "Map Initializer",
            }
        }
    };

    map *buffer = NULL;
    status_code __code = map_initialize(&buffer, MAP_TYPE_HASHMAP, 
                NO_DUPLICATES, elements, 2);
    if (PASS != __code) {
        fprintf(stderr, "Error = %d\n", __code);
        return __code;
    } else {
        fprintf(stderr, "Passed Init\n");
    }

    __code = map_iterator(buffer, &iterator_callback);
    if (PASS != __code) {
        fprintf(stderr, "%s %d\n",
                "Iterating has failed!", __code);
    } else {
        fprintf(stdout, "Iterated successfully!\n");
    }

    __code = map_deallocate(&buffer);
    if (PASS != __code) {
        fprintf(stderr, "Error = %d\n", __code);
        return __code;
    }

    return 0;
}