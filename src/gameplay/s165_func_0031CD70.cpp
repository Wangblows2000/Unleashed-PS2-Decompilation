#include "common.h"
extern "C" s32 func_006B2C58(void*);
extern "C" s32 func_006B2DC0(void*, s32);
struct E0031CD70 { void* p; char pad[0x20]; };
struct S0031CD70 { char pad[0x28]; E0031CD70 e[1]; };
extern "C" s32 func_0031CD70(S0031CD70* self, s32 i, s32 m) {
    s32 r = -0x3C0;
    void* p = *(void**)((char*)self + i * 0x24 + 0x28);
    if (p) {
        if (m == 2) r = func_006B2C58(p);
        else r = func_006B2DC0(p, m);
    }
    return r;
}
