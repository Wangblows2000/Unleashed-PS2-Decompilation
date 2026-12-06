#include "common.h"
extern "C" s32 func_00119AD0(void* a);
extern "C" s32 sq_throwerror(void* a, void* s);
extern "C" s32 func_0030A700(f32* o, void* a, int k);
extern "C" u8 D_007F6D00[];
struct S42E { char pad[0x284]; f32 f284; };
extern "C" s32 TNPCModel_SqSetAlpha(S42E* t, void* a) {
    f32 v;
    if (func_00119AD0(a) != 2) return sq_throwerror(a, D_007F6D00);
    if (func_0030A700(&v, a, 2) == 0) return sq_throwerror(a, D_007F6D00);
    t->f284 = v;
    return 0;
}
/* TNPCModel_SqSetAlpha was func_004094E0 (address 0x004094E0); evidence: analysis/naming/names.csv */
