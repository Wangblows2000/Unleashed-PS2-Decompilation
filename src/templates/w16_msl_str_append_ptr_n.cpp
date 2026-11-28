// Family template: MSL-like basic_string<char>::append(s, n) (TENTATIVE): tail of
// replace(size(), 0, s, s + n, tag) through the w16_msl_str_replace_range_tag function func_@A0@; the empty
// iterator-category tag has a user-written empty constructor, so its (uninitialised) byte is passed in $t1.
// size() reads the two-form representation (bit 0 of word 0 set: size word 1; clear: bits 7..1 of byte 0).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W16STR_TAGFWD
#define DEF_W16STR_TAGFWD
struct W16TStrShort {
    u8 is_long : 1;
    u8 size : 7;
};
struct W16TStr {
    union {
        W16TStrShort s;
        u32 w0;
    };
    u32 size_;
    char* data;
    u32 size() const { return (w0 & 1) ? size_ : s.size; }
};
struct W16FwdTag {
    W16FwdTag() {}
};
#endif
extern "C" W16TStr* func_@A0@(W16TStr* self, u32 pos, u32 n1, const char* first, const char* last, W16FwdTag tag);
extern "C" W16TStr* func_@SELF@(W16TStr* self, const char* s, u32 n) {
    return func_@A0@(self, self->size(), 0, s, s + n, W16FwdTag());
}
