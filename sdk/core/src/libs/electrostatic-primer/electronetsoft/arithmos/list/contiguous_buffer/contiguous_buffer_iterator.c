#include <electronetsoft/arithmos/adt/list.h>
#include <electronetsoft/arithmos/list/list_companion.h>
#include <electronetsoft/arithmos/list/contiguous_buffer.h>

status_code contiguous_buffer_iterator(list *buffer,
                                    iterator_info info,
                                    status_code (*callback)(list *, iterator_info, list_element *)) {
    if (rvalue(buffer) == NULL || rvalue(callback) == NULL) {
        return EUNDEFINEDBUFFER;
    }
    if (info.length > buffer->capacity) {
        return EBUFFERTURNCATION;
    }
    if (info.index >= info.length) {
        return EBUFFERTURNCATION;
    }
    status_code __code = PASS;
    for (uint64_t i = info.index; i < info.length; i += info.rate) {
        __code = callback(buffer, (iterator_info) {
            .index = i,
            .length = buffer->capacity,
            .metadata = info.metadata,
            .rate = info.rate
        }, (buffer->elements + i));
        // use the return value as a control variable
        if (PASS != __code) {
            return __code;
        }
    }
    return __code;
}