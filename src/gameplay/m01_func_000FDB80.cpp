#include "common.h"
struct E000FDB80 { char pad[0x2C]; };
struct S000FDB80 { char pad[0x1C]; s32 n; E000FDB80* e; };
extern "C" void* func_000FDB80(S000FDB80* s, s32 i) {
    void* r;
    if (i >= s->n || s->e == 0) { r = s; } else { r = &s->e[i]; }
    return r;
}
