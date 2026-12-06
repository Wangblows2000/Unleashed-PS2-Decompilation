#include "common.h"
struct E { int flags; char* p; };
struct T { char pad[0x34]; int n; };
extern "C" E* func_00157790(T* t, int i);
extern "C" E* func_00157770(T* t, int i);
extern "C" s32 sq_throwerror(T* t, char* s);
extern "C" char D_007AABD0[];
extern "C" s32 sq_gettypetag(T* t, int idx, s32* out) {
    E* e;
    if (idx >= 0) e = func_00157790(t, idx + t->n - 1);
    else e = func_00157770(t, idx);
    s32 r;
    switch (e->flags) {
    case 0xA008000: *out = *(s32*)(*(char**)(e->p + 0x1C) + 0x4C); break;
    case 0xA000080: *out = *(s32*)(e->p + 0x24); break;
    case 0x8004000: *out = *(s32*)(e->p + 0x4C); break;
    default: r = -1; goto done;
    }
    r = 0;
done:
    if (r < 0) return sq_throwerror(t, D_007AABD0);
    return 0;
}
/* sq_gettypetag was func_00119760 (address 0x00119760); evidence: analysis/naming/names.csv */
