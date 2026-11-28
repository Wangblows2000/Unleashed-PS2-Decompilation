// Family template: three-way string compare wrapper cmp(a, b) = a.compare(0, a.size(), b.data(), b.size())
// tail-calling func_@A0@(a, pos, n1, s, n2); MSL short-string layout (bit 0 = long flag, size in bits 1..7,
// inline data at +1; long: size +4, data +8). Used as the ordering of string-keyed maps (w16 find-or-insert,
// w12_msl_tree_find_cmpfn). Roles TENTATIVE.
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
extern "C" s32 func_@A0@(const W16TStr* self, u32 pos, u32 n1, const char* s, u32 n2);
extern "C" s32 func_@SELF@(const W16TStr* a, const W16TStr* b) {
    const char* d;
    u32 n;
    if (!(b->w0 & 1)) {
        d = (const char*)b + 1;
        n = b->s.size;
    } else {
        d = b->data;
        n = b->size_;
    }
    return func_@A0@(a, 0, a->size(), d, n);
}
