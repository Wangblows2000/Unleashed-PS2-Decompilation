#include "common.h"
struct E000FDA10 { char pad[0x2C]; };
struct S000FDA10 { char pad[0x1C]; s32 n; E000FDA10* e; };
extern "C" void* func_000FDA10(S000FDA10* s, s32 i) {
    void* r;
    if (i >= s->n || s->e == 0) { r = s; } else { r = &s->e[i]; }
    return r;
}
