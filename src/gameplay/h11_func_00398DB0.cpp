#include "common.h"
extern "C" s32 D_00873438;
extern "C" void* D_00873434;
extern "C" void* func_000D6BD0(s32 n);
extern "C" void* StaticGimSonicRocket_Construct(void* p);
extern "C" void func_00398DB0(void) {
    D_00873438 = D_00873438 + 1;
    if (D_00873434 != 0) {
        return;
    }
    void* p = func_000D6BD0(0x28);
    if (p != 0) {
        p = StaticGimSonicRocket_Construct(p);
    }
    D_00873434 = p;
}
