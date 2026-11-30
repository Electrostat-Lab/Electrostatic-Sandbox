#include <electronetsoft/util/types.h>
#include <electronetsoft/arithmos/adt/map.h>
#include <electronetsoft/util/console/colors.h>
#include <stdint.h>
#include <stdio.h>

static inline status_code iterator_callback(map *hashmap, map_element *element) {
    fprintf(stdout, "Iterated element = (%s, %s)\n", element->key.address.str,
            (const char *) element->value.data);
    return PASS;
}

static inline uint64_t hashmap_get_capacity(map *hashmap) {
    uint64_t capacity = 0;
    status_code __code = map_get_capacity(hashmap, &capacity);
    if (PASS != __code) {
        map_deallocate(&hashmap);
        fprintf(stdout, "Failed to get capacity %d\n", __code);
        exit(__code);
    }
    return capacity;
}

int main() {
    map *hashmap = NULL;

    status_code __code = map_allocate(&hashmap, MAP_TYPE_HASHMAP, ALLOW_DUPLICATES);
    if (PASS != __code) {
        return __code;
    }

    __code = map_initialize(hashmap);
    if (PASS != __code) {
        fprintf(stdout, "%d\n", __code);
        map_deallocate(&hashmap);
        return __code;
    }

    typed_pointer __key_0 = (typed_pointer) {
        .address.str = "test_hashes",
        .type = TYPE_STR
    };

    typed_pointer __key_1 = (typed_pointer) {
        .address.str = "hashes_test",
        .type = TYPE_STR
    };

    typed_pointer __key_2 = (typed_pointer) {
        .address.str = "test_hashes112",
        .type = TYPE_STR
    };

    map_operations *operations = NULL;
    __code = map_get_operations(hashmap, &operations);
    if (PASS != __code) {
        map_deallocate(&hashmap);
        return __code;
    }

    __code = operations->insert(hashmap, &((map_element) {
        .key = __key_0,
        .value = ((list_element) {
            .type = ELEMENT_MAP_ITEM,
            .data = "Data 00"
        })
    }));
    if (PASS == __code) {
        fprintf(stderr, "%s %d\n",
                GREEN "Inserting Success" RESET, __code);
    } else {
        fprintf(stderr, "%s %d\n",
                RED "Inserting Failed: Buffer Exists; Data Updated!" RESET, __code);
    }

    __code = operations->insert(hashmap, &((map_element) {
            .key = __key_1,
            .value = ((list_element) {
                    .type = ELEMENT_MAP_ITEM,
                    .data = "Data 01"
            })
    }));
    if (PASS == __code) {
        fprintf(stderr, "%s %d\n",
                GREEN "Inserting Success" RESET, __code);
    } else {
        fprintf(stderr, "%s %d\n",
                RED "Inserting Failed: Buffer Exists; Data Updated!" RESET, __code);
    }

    __code = operations->insert(hashmap, &((map_element) {
            .key = __key_2,
            .value = ((list_element) {
                    .type = ELEMENT_MAP_ITEM,
                    .data = "Data 00"
            })
    }));
    if (PASS == __code) {
        fprintf(stderr, "%s %d\n",
                GREEN "Inserting Success" RESET, __code);
    } else {
        fprintf(stderr, "%s %d\n",
                RED "Inserting Failed: Buffer Exists; Data Updated!" RESET, __code);
    }

    __code = operations->insert(hashmap, &((map_element) {
            .key = __key_0,
            .value = ((list_element) {
                    .type = ELEMENT_MAP_ITEM,
                    .data = "Data 013132"
            })
    }));
    if (PASS == __code) {
        fprintf(stderr, "%s %d\n",
                GREEN "Inserting Success" RESET, __code);
    } else {
        fprintf(stderr, "%s %d\n",
                RED "Inserting Failed: Buffer Exists; Data Updated!" RESET, __code);
    }

    map_element out = {
    };
    __code = operations->get(hashmap, __key_0, &out);
    if (PASS != __code) {
        fprintf(stderr, "%s %d\n",
                "Error while retrieving the Map item!", __code);
    } else {
        fprintf(stdout, "LOG Data item %s\n",
                (const char *) out.value.data);
    }

    __code = operations->iterator(hashmap, &iterator_callback);
    if (PASS != __code) {
        fprintf(stderr, "%s %d\n",
                "Iterating has failed!", __code);
    } else {
        fprintf(stdout, "Iterated successfully!\n");
    }

   __code = operations->remove(hashmap, __key_0);
   if (PASS != __code) {
       fprintf(stderr, "%s %d\n",
               "Error while retrieving the Map item!", __code);
   }

    __code = operations->contains_all(hashmap,
    (typed_pointer[]) {
            __key_1, __key_2
    }, 2);
    if (PASS != __code) {
        fprintf(stderr, "%s %d\n",
                RED "Contains Failed!" RESET, __code);
    } else {
        fprintf(stdout, GREEN "Contains Passed!\n" RESET);
    }

    __code = operations->get(hashmap, __key_0, &out);
    if (PASS != __code) {
        fprintf(stderr, "%s %d\n",
                "Error while retrieving the Map item!", __code);
    } else {
        fprintf(stdout, "LOG Data item %s\n",
                (const char *) out.value.data);
    }

    __code = operations->rehash(hashmap, hashmap_get_capacity(hashmap) << 4);
    if (PASS != __code) {
        fprintf(stderr, "%s %d\n",
                "Resizing has failed!", __code);
    } else {
        fprintf(stdout, "Resizing succeeded with size = (%lu)\n",
                hashmap_get_capacity(hashmap));
    }

    __code = operations->rehash(hashmap, hashmap_get_capacity(hashmap) << 4);
    if (PASS != __code) {
        fprintf(stderr, "%s %d\n",
                "Resizing has failed!", __code);
    } else {
        fprintf(stdout, "Resizing succeeded with size = (%lu)\n",
                hashmap_get_capacity(hashmap));
    }

    __code = operations->rehash(hashmap, hashmap_get_capacity(hashmap) << 4);
    if (PASS != __code) {
        fprintf(stderr, "%s %d\n",
                "Resizing has failed!", __code);
    } else {
        fprintf(stdout, "Resizing succeeded with size = (%lu)\n",
                hashmap_get_capacity(hashmap));
    }

    __code = operations->get(hashmap, __key_0, &out);
    if (PASS != __code) {
        fprintf(stderr, "%s %d\n",
                "Error while retrieving the Map item!", __code);
    } else {
        fprintf(stdout, "LOG Data item %s\n",
                (const char *) out.value.data);
    }

    __code = map_deallocate(&hashmap);
    if (PASS != __code) {
        fprintf(stderr, "%s %d\n",
                "Error while de-initializing the Map!", __code);
    }

    return 0;
}