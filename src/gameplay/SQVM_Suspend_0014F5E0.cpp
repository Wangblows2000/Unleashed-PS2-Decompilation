#include "common.h"
extern "C" char D_007AC1C0[];
extern "C" char D_007AC1F0[];
extern "C" s32 sq_throwerror(void* o, const char* s);
struct O { char pad[0x84]; s32 f84; s32 f88; };
extern "C" s32 SQVM_Suspend(O* o) {
    if (o->f88) return sq_throwerror(o, D_007AC1C0);
    if (o->f84 != 2) return sq_throwerror(o, D_007AC1F0);
    return -0x29A;
}
/* SQVM_Suspend was func_0014F5E0 (address 0x0014F5E0); evidence: analysis/naming/names.csv */
