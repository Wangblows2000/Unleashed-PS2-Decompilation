#include "common.h"
struct E { int flags; char* p; };
struct T { char pad[0x34]; int n; };
extern "C" E* func_00157790(T* t, int i);
extern "C" E* func_00157770(T* t, int i);
extern "C" s32 sq_throwerror(T* t, char* s);
extern "C" char D_007AABD0[];
extern "C" s32 sq_settypetag(T* t, int idx, s32 v) {
    E* e;
    if (idx >= 0) e = func_00157790(t, idx + t->n - 1);
    else e = func_00157770(t, idx);
    switch (e->flags) {
    case 0xA000080: *(s32*)(e->p + 0x24) = v; break;
    case 0x8004000: *(s32*)(e->p + 0x4C) = v; break;
    default: return sq_throwerror(t, D_007AABD0);
    }
    return 0;
}
/* sq_settypetag was func_00119630 (address 0x00119630); evidence: analysis/naming/names.csv */
