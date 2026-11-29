#include "common.h"
struct E { char b[16]; };
struct X { int idx; char pad[0xC]; E e[1]; };
struct G { char pad[0x50]; E y; char p2[0xA60 - 0x60]; X x; };
extern "C" G* D_008732D0;
extern "C" E* func_002F8B80(f32 t) {
    if (t == 1.0f) { X* x = &D_008732D0->x; return &x->e[x->idx]; }
    return &D_008732D0->y;
}
