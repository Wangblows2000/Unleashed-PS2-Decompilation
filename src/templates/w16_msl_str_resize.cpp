// Family template: MSL-like basic_string<char>::resize(n, c) (TENTATIVE): if size() < n,
// replace(size(), 0, n - size(), c) else replace(n, size() - n, 0, 0) through the fill-replace func_@A0@
// (this, pos, n1, count, c). size() reads the two-form representation.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W16STR_FWD
#define DEF_W16STR_FWD
struct W16FStrShort {
    u8 is_long : 1;
    u8 size : 7;
};
struct W16FStr {
    union {
        W16FStrShort s;
        u32 w0;
    };
    u32 size_;
    char* data;
    u32 size() const { return (w0 & 1) ? size_ : s.size; }
};
#endif
extern "C" W16FStr* func_@A0@(W16FStr* self, u32 pos, u32 n1, u32 n2, char c);
extern "C" void func_@SELF@(W16FStr* self, u32 n, char c) {
    u32 sz = self->size();
    if (sz < n) func_@A0@(self, sz, 0, n - sz, c);
    else func_@A0@(self, n, sz - n, 0, 0);
}
