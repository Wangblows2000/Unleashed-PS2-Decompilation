#include "common.h"
extern u32 D_00873550;
extern u32 D_0087354C;
extern "C" u32 func_000D6BD0(s32 a0);
extern "C" u32 func_003D69D0(u32 a0);
extern "C" void func_003D6980(void) {
    D_00873550 = D_00873550 + 1;
    if (D_0087354C == 0) {
        u32 p = func_000D6BD0(0xB4);
        if (p != 0) {
            p = func_003D69D0(p);
        }
        D_0087354C = p;
    }
}
