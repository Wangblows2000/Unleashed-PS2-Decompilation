#include "common.h"
extern "C" s32* func_0013EAE0(s32* p, u32 oldBytes, u32 newBytes);
struct Vec_0012D7C0 { s32* data; u32 size; u32 cap; };
extern "C" s32* func_0012D7C0(Vec_0012D7C0* v, const s32* x) {
    u32 sz = v->size; u32 cap = v->cap;
    if (cap <= sz) { u32 n = sz * 2; n = n ? n : 4; v->data = func_0013EAE0(v->data, cap * 4, n * 4); v->cap = n; }
    u32 i = v->size++;
    s32* p = &v->data[i];
    if (p) *p = *x;
    return p;
}
