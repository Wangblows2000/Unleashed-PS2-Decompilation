#include "common.h"
struct T { char pad[0x34]; s32 base; };
struct E { s32 type; s32 v; };
extern "C" E* func_00157790(void* t, s32 i);
extern "C" E* func_00157770(void* t);
extern "C" s32 func_00119270(T* t, s32 i, s32* out) {
    E* e;
    if (i >= 0) e = func_00157790(t, i + t->base - 1);
    else e = func_00157770(t);
    if (e->type == 0x01000008) {
        *out = e->v;
        return 0;
    }
    return -1;
}
