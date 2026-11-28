// Family template: MSL-like basic_string<char>::replace(pos, n1, str, pos2, n2) (TENTATIVE): func_@A1@(&str,
// &data, &size) reads str's buffer; pos2 > size reports through func_@A2@(D_@A3@); n2 = *min-like
// func_@A4@(&n2, &avail) (out of line, by reference); then the w16 replace func_@A0@(this, pos, n1,
// data + pos2, data + pos2 + n2, tag).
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
extern "C" void func_@A1@(const W16TStr* s, const char** d, u32* n);
extern "C" void func_@A2@(const char* msg);
extern "C" char D_@A3@[];
extern "C" const u32* func_@A4@(const u32* a, const u32* b);
extern "C" W16TStr* func_@SELF@(W16TStr* self, u32 pos, u32 n1, const W16TStr* str, u32 pos2, u32 n2) {
    const char* d;
    u32 sz;
    func_@A1@(str, &d, &sz);
    if (sz < pos2) func_@A2@(D_@A3@);
    d += pos2;
    u32 avail = sz - pos2;
    n2 = *func_@A4@(&n2, &avail);
    return func_@A0@(self, pos, n1, d, d + n2, W16FwdTag());
}
