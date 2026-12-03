//
// ADT file for the Lists, is analogous to the Java Util List interface.
// Author: pavl_g.
// Based on: the OpenJDK under the terms of the GNU General Public License version 2, Oracle Foundation.
// Conceptually Based on: the Finite-Automata Theory.
//

//
// Scientific basis:
// According to the Scientific Ontology, the Designation part of the relations
// defines relations between objects and constructs; which ends by assigning
// some constructs to some objects, and so by applying this relation here
// we could deduce that this file can literally hold the "constructor routines"
// for different objects; the routines are the way that we change the direction
// of the deterministic automata in procedural programming.
//

//
// Hierarchial architectural pattern for "List" Abstract Data Type in Arithmos:
//                             ADT Layer ## list ##
// [struct list - struct list_element - struct list_function_table - enum list_type]
//         ----Sortables AND Searchables (Pre-sorted and Non-sorted)----
//      [Note: Sorting and Searching algorithms are separated in another utilities.]
// |||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||| ## Specializations
// /                     \                    \                         \
// contiguous_buffer     linked_buffer       memorypool_buffer
//                           \
//              [doubly_linked_buffer - circular_linked_buffer - unrolled_linked_buffer]
//
// NB:
// * Starting from [list *] that you declare, the framework allocates a struct list 
// (incomplete type that you can't access), and then uses a [list_element *]
// living inside struct list as the main pointer that allocates the memory buffer
// of [list_element]s using `calloc` or using the combination [`malloc` + `memset(buffer, 0)`].

#ifndef _LIST_H_
#define _LIST_H_

#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
#include <electronetsoft/arithmos/memory/patcher.h>
#include <electronetsoft/util/utilities.h>
#include <electronetsoft/util/types.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

struct list_element {
  void *data; // Generic pointer to actual data of type: (void *)
  typed_pointer metadata;
  uint64_t size;
  status_code (*compare)(list_element *, list_element *);
  element_type type;
};

struct iterator_info {
  uint64_t index; // Index to start iteration from
  uint64_t length; // Size of the buffer to-be-iterated
  uint64_t rate; // Amount of elements processed in each iteration
  typed_pointer metadata;
};

struct list_processors {
  status_code (*on_collision)(list *, uint64_t, list_element *);
  status_code (*on_collision_overwrite)(list *, uint64_t, list_element *);
};

struct list_operations {
  status_code (*contains)(list *, list_element *);
  status_code (*compare)(list *, list_element *);
  status_code (*iterator)(list *, iterator_info,
          status_code (*callback)(list *, iterator_info, list_element *));
  status_code (*add)(list *, list_element *);
  status_code (*insert)(list *, list_element *, uint64_t);
  status_code (*insert_overwrite)(list *, list_element *, uint64_t);
  status_code (*get)(list *, uint64_t, list_element *);
  status_code (*index_of)(list *, list_element *, uint64_t *);
  status_code (*calculate_resize)(list *, uint64_t, uint16_t, void *);
  status_code (*update_buffer_size)(list *, uint64_t, void *);
  status_code (*remove_by_element)(list *, list_element *);
  status_code (*remove_by_index)(list *, uint64_t);
  status_code (*contains_all)(list *, list_element *, uint64_t);
  status_code (*add_all)(list *, list_element *, uint64_t);
  status_code (*remove_all)(list *, list_element *, uint64_t);
  status_code (*retains_all)(list *, list_element *, uint64_t);
  status_code (*get_start_address)(list *, list_element **);
  status_code (*get_end_address)(list *, list_element **);
};

status_code list_allocate(list **, list_type, collision_scheme, uint64_t);
status_code list_deallocate(list **);

status_code list_initialize(list *);

status_code list_set_collision_scheme(list *, collision_scheme);
status_code list_set_operations(list *, list_operations *);

status_code list_get_collision_scheme(list *, collision_scheme *);
status_code list_get_position(list *, uint64_t *);
status_code list_get_capacity(list *, uint64_t *);
status_code list_get_hashkey(list *, uint64_t *);

status_code list_get_position_address(list *, const uint64_t **);
status_code list_get_capacity_address(list *, const uint64_t **);
status_code list_get_hashkey_address(list *, const uint64_t **);

status_code list_get_memory_buffer(list *, memory_partition *);
status_code list_get_memory_buffer_address(list *, const memory_partition **);

status_code list_get_type(list *, list_type *);
status_code list_get_operations(list *, list_operations **);
status_code list_get_operations_address(list *, const list_operations ***);

#ifdef __cplusplus
}
#endif
#endif