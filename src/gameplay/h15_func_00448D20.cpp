#include "common.h"
extern s32 D_008736E8;
extern void* D_008736E4;
extern "C" void* func_000D6BD0(s32);
extern "C" void* StaticGimSonicBreakablePiece_Construct(void*);
extern "C" void func_00448D20(void) {
    D_008736E8 = D_008736E8 + 1;
    if (D_008736E4 == 0) {
        void* p = func_000D6BD0(0x24);
        if (p != 0) {
            p = StaticGimSonicBreakablePiece_Construct(p);
        }
        D_008736E4 = p;
    }
}
