// near miss: 6/15, MW folds call==0 to sltu/xori; original keeps branch pair
#include "common.h"
extern "C" void* D_00873298;
extern "C" s32 func_002DB3C0(void*, s32);
extern "C" s32 func_00404370(s32, s32* a) {
    void* p = D_00873298;
    if (!p) return 0;
    if (func_002DB3C0(p, *a)) return 0;
    return 1;
}
