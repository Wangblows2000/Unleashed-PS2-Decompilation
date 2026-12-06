#include "common.h"
extern "C" s32 func_00119AD0(void* a);
extern "C" s32 sq_throwerror(void* a, void* s);
extern "C" s32 func_0030A710(s32* o, void* a, int k);
extern "C" void func_00406C90(void* t, s32 v);
extern "C" u8 D_007F6BE0[];
extern "C" s32 TNPCModel_SqSetTexture(char* t, void* a) {
    s32 v;
    if (func_00119AD0(a) != 2) return sq_throwerror(a, D_007F6BE0);
    if (func_0030A710(&v, a, 2) == 0) return sq_throwerror(a, D_007F6BE0);
    func_00406C90(t + 0x50, v);
    return 0;
}
/* TNPCModel_SqSetTexture was func_00408FA0 (address 0x00408FA0); evidence: analysis/naming/names.csv */
