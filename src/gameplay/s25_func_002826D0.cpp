#include "common.h"
extern "C" s32 func_00288DA0(void* p);
extern "C" void func_00288E60(void* out, s32 idx, s32 v, void** t);
struct S25A { char pad[0xC]; void* e; };
struct S25B { char pad[0x2C]; s32 k; void** tab; };
extern "C" void func_002826D0(void** out, S25A* a, s32 idx) {
    S25B* b = (S25B*)a->e;
    s32 k = b->k;
    if (k == func_00288DA0(out)) {
        *out = b->tab[idx];
    } else {
        func_00288E60(out, idx, k, b->tab);
    }
}
