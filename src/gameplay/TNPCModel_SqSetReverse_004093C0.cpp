#include "common.h"
extern "C" s32 func_00119AD0(void* a);
extern "C" s32 sq_throwerror(void* a, void* s);
extern "C" s32 func_0030A6E0(s32* o, void* a, int k);
extern "C" u8 D_007F6CA0[];
struct S42E { char pad[0x280]; u8 f280; };
extern "C" s32 TNPCModel_SqSetReverse(S42E* t, void* a) {
    s32 v;
    if (func_00119AD0(a) != 2) return sq_throwerror(a, D_007F6CA0);
    if (func_0030A6E0(&v, a, 2) == 0) return sq_throwerror(a, D_007F6CA0);
    t->f280 = v != 0;
    return 0;
}
/* TNPCModel_SqSetReverse was func_004093C0 (address 0x004093C0); evidence: analysis/naming/names.csv */
