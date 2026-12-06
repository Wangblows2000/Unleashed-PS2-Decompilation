#include "common.h"
struct E { char p0[0x38]; s32 n38; char p3c[0x4C - 0x3C]; u32 f4c; };
struct L { s32 n; E* e; };
extern "C" s32 func_005344D0(E*);
extern "C" s32 func_00528290(L* l) {
    E* e = l->e; s32 i = 0; s32 sum = 0;
    if (l->n > 0) {
        do {
            if (!(e->f4c & 0x600)) {
                if (!e->n38) e->n38 = func_005344D0(e);
                sum += e->n38;
            }
            i++; e++;
        } while (i < l->n);
    }
    return sum;
}
