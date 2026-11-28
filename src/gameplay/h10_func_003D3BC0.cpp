#include "common.h"
extern "C" s32 func_0024F100(s32 a0);
extern "C" void func_003D3A20(s32 a0, s32 a1, s32 a2);
extern "C" void func_0024F0D0(s32 a0);
extern "C" void func_003D3BC0(s32 self, s32 a1) {
    s32 d = func_0024F100(1);
    func_003D3A20(self / d, a1, 0);
    func_0024F0D0(self);
}
