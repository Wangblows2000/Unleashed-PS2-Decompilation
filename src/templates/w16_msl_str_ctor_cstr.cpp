// Family template: MSL-like basic_string<char> member forwarding to the w16_msl_str_replace_range_tag
// function func_@A0@ (replace(pos, n1, first, last, tag); TENTATIVE identification): constructor from s: zero the 3
// words, n = strlen-like func_@A1@(s), reserve-like func_@A2@(this, n), replace(0, 0, s, s + n, tag).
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
extern "C" u32 func_@A1@(const char* s);
extern "C" void func_@A2@(W16TStr* self, u32 n);
extern "C" W16TStr* func_@A0@(W16TStr* self, u32 pos, u32 n1, const char* first, const char* last, W16FwdTag tag);
extern "C" void func_@SELF@(W16TStr* self, const char* s) {
    u32* w = (u32*)self;
    for (u32 i = 0; i < 3; i++) w[i] = 0;
    u32 n = func_@A1@(s);
    func_@A2@(self, n);
    func_@A0@(self, 0, 0, s, s + n, W16FwdTag());
}
