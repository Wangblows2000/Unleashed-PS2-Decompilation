#include "common.h"
struct S { int b; int e; int off; char* base; };
union U { u32 u; f32 f; };
extern "C" f32 func_002B8200(S* s) {
    if (s->e != s->b) {
        u32 w = *(u32*)(s->base + s->off);
        U x;
        x.u = ((w & 0xFF000000) >> 24) | ((w & 0x00FF0000) >> 8) | ((w & 0xFF00) << 8) | ((w & 0xFF) << 24);
        return x.f;
    }
    return *(f32*)(s->base + s->off);
}
