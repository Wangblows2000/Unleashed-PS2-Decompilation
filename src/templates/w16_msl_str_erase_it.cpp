// Family template: MSL-like basic_string<char> member forwarding to the w16_msl_str_replace_range_tag
// function func_@A0@ (replace(pos, n1, first, last, tag); TENTATIVE identification): erase(pos) =
// replace(pos - data(), 1, 0, 0, tag); returns pos (iterator returned through a hidden pointer;
// the iterator argument arrives as a 64-bit value and is narrowed at each use).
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
#ifndef DEF_W16_STRIT
#define DEF_W16_STRIT
struct W16StrIt {
    char* p;
    W16StrIt(char* q) : p(q) {}
};
#endif
extern "C" W16TStr* func_@A0@(W16TStr* self, u32 pos, u32 n1, const char* first, const char* last, W16FwdTag tag);
extern "C" W16StrIt func_@SELF@(W16TStr* self, long pos) {
    char* d = (self->w0 & 1) ? self->data : (char*)self + 1;
    func_@A0@(self, (char*)pos - d, 1, 0, 0, W16FwdTag());
    return W16StrIt((char*)pos);
}
