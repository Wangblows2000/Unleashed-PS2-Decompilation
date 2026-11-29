#include "common.h"
extern "C" void* D_00872F48;
struct S { char pad0[0x96]; u8 b96; char pad1[0x158 - 0x97]; u8 b158; u8 b159; char pad2[3]; u8 b15D; };
extern "C" void* func_001ED970(void* p);
extern "C" s32 func_004BE310(void* m);
extern "C" void func_004BE6F0(S* s);
extern "C" s32 func_004BE2A0(void* m);
extern "C" void func_004BEE40(void* m);
extern "C" s32 func_005104D0(S* s);
extern "C" void func_00513B40(S* s, s32 n);
extern "C" void func_003E83D0(S* s);
extern "C" void func_0050CA80(S* s) {
    void* m = func_001ED970(D_00872F48);
    if (!func_004BE310(m)) return;
    switch (s->b96) {
    case 0:
        func_004BE6F0(s);
        if (!func_004BE2A0(m)) {
            func_004BEE40(m);
            s->b158 = 3;
            s->b96++;
        }
        break;
    case 1:
        if (!(u8)func_005104D0(s)) {
            if (s->b159 == 0) {
                s->b15D = 1;
                func_00513B40(s, 15);
                func_003E83D0(s);
            } else if (s->b159 == 1) {
                func_00513B40(s, 14);
                func_003E83D0(s);
            }
        }
        break;
    }
}
