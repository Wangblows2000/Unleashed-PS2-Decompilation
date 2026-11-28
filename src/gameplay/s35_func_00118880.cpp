#include "common.h"
struct V118880 { s32* data; u32 size; u32 cap; };
extern "C" s32* func_0013EAE0(s32* p, u32 a, u32 b);
extern s32 D_00870A64;
extern "C" void func_00118880(V118880* t, V118880* o) {
    u32 n = o->size;
    if (t->cap < n) {
        u32 nc = n ? n : 4;
        t->data = func_0013EAE0(t->data, t->cap << 2, nc << 2);
        t->cap = nc;
    }
    if (t->size < n) {
        while (t->size < n) {
            s32* s = t->data + t->size;
            if (s) *s = D_00870A64;
            t->size++;
        }
    } else {
        t->size = n;
    }
    for (u32 i = 0; i < o->size; i++) {
        s32* s = t->data + i;
        if (s) *s = o->data[i];
    }
    t->size = o->size;
}
