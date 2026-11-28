#include "common.h"
struct Vec { int pad; u32 size; u32* data; };
extern "C" u32* func_0022BD60(Vec* v, u32* a, u32* b) {
    if (a == b) return a;
    u32* end = v->data + v->size;
    s32 n = end - b;
    if (n) {
        u32* s;
        u32* d;
        d = a;
        s = b;
        goto test;
    body:
        *d = *s; s++; d++;
    test:
        if (s < end) goto body;
    }
    v->size -= b - a;
    return a;
}
