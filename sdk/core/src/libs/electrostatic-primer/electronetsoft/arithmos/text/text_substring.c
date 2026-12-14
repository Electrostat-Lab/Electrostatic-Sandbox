#include <electronetsoft/arithmos/adt/text.h>
#include <electronetsoft/arithmos/patterns/pattern_matching.h>

status_code text_substring(text in, text pattern0,
                            text pattern1,
                            text_string *substring) {
    if (NULL == substring) {
        return EUNDEFINEDBUFFER;
    }

    if (NULL == in.chars || '\0' == in.chars[0]) {
        return EUNDEFINEDBUFFER;
    }

    if (in.length <= 0 || '\0' == in.chars[in.length - 1]) {
        return EBUFFERTURNCATION;
    }

    if (NULL == pattern0.chars || '\0' == pattern0.chars[0]) {
        return EUNDEFINEDBUFFER;
    }

    if (pattern0.length <= 0 || '\0' == pattern0.chars[pattern0.length - 1]) {
        return EBUFFERTURNCATION;
    }

    if (NULL == pattern1.chars || '\0' == pattern1.chars[0]) {
        return EUNDEFINEDBUFFER;
    }

    if (pattern1.length <= 0 || '\0' == pattern1.chars[pattern1.length - 1]) {
        return EBUFFERTURNCATION;
    }

    text_string __substring_0 = {
          .start_index = 0,
          .length = 0
    };
    status_code __code = text_pattern_match(in, pattern0, &__substring_0);
    if (PASS != __code) {
        return __code;
    }

    text_string __substring_1 = {
          .start_index = 0,
          .length = 0
    };
    __code = text_pattern_match(in, pattern1, &__substring_1);
    if (PASS != __code) {
        return __code;
    }

    if (__substring_0.length < __substring_1.length) {
        return EBUFFERTURNCATION;
    }

    substring->start_index = __substring_0.start_index;
    substring->length = __substring_1.start_index - __substring_0.start_index;

    return PASS;
}