#include "common.h"
struct T { char pad[0x34]; s32 base; };
struct E { s32 type; union { f32 f; s32 i; } v; };
extern "C" E* func_00157790(void* t, s32 i);
extern "C" E* func_00157770(void* t);
extern "C" s32 sq_getinteger(T* t, s32 i, s32* out) {
    E* e;
    if (i >= 0) e = func_00157790(t, i + t->base - 1);
    else e = func_00157770(t);
    u32 ty = e->type;
    if (ty & 0x04000000) {
        s32 r;
        if (ty == 0x05000004) r = (s32)e->v.f;
        else r = e->v.i;
        *out = r;
        return 0;
    }
    return -1;
}
/* sq_getinteger was func_00119170 (address 0x00119170); evidence: analysis/naming/names.csv */
