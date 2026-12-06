#include "common.h"
struct SQVM;
extern "C" f32 fabsf(f32);
extern "C" s32 func_00119AD0(SQVM* L);
extern "C" s32 func_0030A6E0(s32* out, SQVM* L, s32 idx);
extern "C" s32 func_0030A700(f32* out, SQVM* L, s32 idx);
extern "C" void func_00116D90(SQVM* L, f32 v);
extern "C" s32 sq_throwerror(SQVM* L, const char* msg);
extern "C" char D_007D2A20[];
extern "C" s32 Standard_SqFabsf(SQVM* L) {
    if (func_00119AD0(L) == 2) {
        s32 i;
        if (func_0030A6E0(&i, L, 2)) {
            func_00116D90(L, fabsf((f32)i));
            return 1;
        }
        f32 f;
        if (func_0030A700(&f, L, 2)) {
            func_00116D90(L, fabsf(f));
            return 1;
        }
    }
    return sq_throwerror(L, D_007D2A20);
}
/* Standard_SqFabsf was func_00309BB0 (address 0x00309BB0); evidence: analysis/naming/names.csv */
