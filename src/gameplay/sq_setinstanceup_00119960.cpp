#include "common.h"
struct T { char pad[0x34]; s32 base; };
struct O { char pad[0x20]; s32 v; };
struct E { s32 type; O* o; };
extern char D_007AABF0[];
extern "C" E* func_00157790(void* t, s32 i);
extern "C" E* func_00157770(void* t);
extern "C" s32 sq_throwerror(void* t, void* s);
extern "C" s32 sq_setinstanceup(T* t, s32 i, s32 v) {
    E* e;
    if (i >= 0) e = func_00157790(t, i + t->base - 1);
    else e = func_00157770(t);
    if (e->type != 0x0A008000) return sq_throwerror(t, D_007AABF0);
    e->o->v = v;
    return 0;
}
/* sq_setinstanceup was func_00119960 (address 0x00119960); evidence: analysis/naming/names.csv */
