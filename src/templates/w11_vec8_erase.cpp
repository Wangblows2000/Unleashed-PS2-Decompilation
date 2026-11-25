// Family template: MSL-like vector<E>::erase(pos) for an 8-byte element {u32, u32} (TENTATIVE): if elements
// follow pos, copy them down one slot (std::copy-like inline loop), decrement the size word at +4, return pos.
// Layout {unk0, size, data}.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W11_VEC8
#define DEF_W11_VEC8
struct W11E8 {
    u32 a;
    u32 b;
};
struct W11Vec8 {
    u32 unk0;
    u32 size;
    W11E8* data;
};
inline W11E8* w11_copy8(W11E8* f, W11E8* l, W11E8* r) {
    for (; f < l; ++f, ++r) *r = *f;
    return r;
}
#endif
extern "C" W11E8* func_@SELF@(W11Vec8* v, W11E8* pos) {
    W11E8* end = v->data + v->size;
    if ((end - pos) - 1 != 0) w11_copy8(pos + 1, end, pos);
    v->size--;
    return pos;
}
