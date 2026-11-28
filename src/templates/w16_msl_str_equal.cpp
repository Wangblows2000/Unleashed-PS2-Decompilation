// Family template: string equality a == b: sizes equal and the three-way compare func_@A0@(a, b)
// (w16_msl_str_compare_str) returns 0; result built as a bool flag. MSL short-string layout as in
// w16_msl_str_compare_str. Roles TENTATIVE.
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
extern "C" s32 func_@A0@(const W16TStr* a, const W16TStr* b);
extern "C" bool func_@SELF@(const W16TStr* a, const W16TStr* b) {
    bool r = false;
    if (a->size() == b->size() && func_@A0@(a, b) == 0) r = true;
    return r;
}
