#include "common.h"
struct T { s32 e; s32* p; };
struct O { char p0[0x30]; s32 hi; s32 lo; };
extern "C" T* func_00157790(O* o, s32 i);
extern "C" T* func_00157770(O* o);
extern "C" void sq_setreleasehook(O* o, s32 idx, s32 val) {
    if (o->hi - o->lo > 0) {
        T* t = idx >= 0 ? func_00157790(o, idx + o->lo - 1) : func_00157770(o);
        switch (t->e) {
        case 0x0A000080: t->p[0x20 / 4] = val; break;
        case 0x0A008000: t->p[0x24 / 4] = val; break;
        case 0x08004000: t->p[0x50 / 4] = val; break;
        }
    }
}
/* sq_setreleasehook was func_0011B2B0 (address 0x0011B2B0); evidence: analysis/naming/names.csv */
