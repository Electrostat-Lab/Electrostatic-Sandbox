#include <electronetsoft/arithmos/adt/text.h>
#include <electronetsoft/arithmos/patterns/pattern_matching.h>

status_code text_pattern_match(text in,
                                text pattern,
                                text_string *out) {
    return find_kmp(in, pattern, out);
}