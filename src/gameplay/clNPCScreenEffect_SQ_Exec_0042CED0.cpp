#include "common.h"
extern "C" u8 D_007F8F70[];
extern "C" s32 func_00119AD0(void*);
extern "C" s32 sq_throwerror(void*, const void*, ...);
extern "C" s32 func_0030A700(f32*, void*);
extern "C" void func_0042C0D0(void*, f32);
extern "C" s32 clNPCScreenEffect_SQ_Exec(void* s, void* a) {
    s32 n = 2;
    if (func_00119AD0(a) != n) return sq_throwerror(a, D_007F8F70, n);
    f32 v;
    if (!func_0030A700(&v, a)) return sq_throwerror(a, D_007F8F70);
    func_0042C0D0(s, v);
    return 0;
}
/* clNPCScreenEffect_SQ_Exec was func_0042CED0 (address 0x0042CED0); evidence: analysis/naming/names.csv */
