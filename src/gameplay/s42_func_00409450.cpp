#include "common.h"
extern "C" s32 func_00119AD0(void* a);
extern "C" s32 sq_throwerror(void* a, void* s);
extern "C" s32 func_0030A6E0(s32* o, void* a, int k);
extern "C" u8 D_007F6CD0[];
struct S42E { char pad[0x281]; u8 f281; };
extern "C" s32 TNPCModel_SqSetDraw(S42E* t, void* a) {
    s32 v;
    if (func_00119AD0(a) != 2) return sq_throwerror(a, D_007F6CD0);
    if (func_0030A6E0(&v, a, 2) == 0) return sq_throwerror(a, D_007F6CD0);
    t->f281 = v != 0;
    return 0;
}
/* TNPCModel_SqSetDraw was func_00409450 (address 0x00409450); evidence: analysis/naming/names.csv */
