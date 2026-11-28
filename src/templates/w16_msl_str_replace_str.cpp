// Family template: MSL-like basic_string<char> member forwarding to the w16_msl_str_replace_range_tag
// function func_@A0@ (replace(pos, n1, first, last, tag); TENTATIVE identification): replace(pos, n1, str) =
// replace(pos, n1, str.data(), str.data() + str.size(), tag).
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
extern "C" W16TStr* func_@SELF@(W16TStr* self, u32 pos, u32 n1, const W16TStr* str) {
    const char* d;
    u32 n;
    if (!(str->w0 & 1)) {
        d = (const char*)str + 1;
        n = str->s.size;
    } else {
        d = str->data;
        n = str->size_;
    }
    return func_@A0@(self, pos, n1, d, d + n, W16FwdTag());
}
