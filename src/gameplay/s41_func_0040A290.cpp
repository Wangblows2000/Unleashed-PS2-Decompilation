#include "common.h"
extern "C" void func_0040A6C0(void* self, int a);
extern "C" void func_003D83D0(void* p, f32 f);
extern "C" void func_0040A290(char* self, f32 dt) {
    f32 step = dt / *(f32*)(self + 0x1A0);
    func_0040A6C0(self, 1);
    f32 v = *(f32*)(self + 0x214) + step;
    *(f32*)(self + 0x214) = v;
    if (v >= 1.0f) {
        *(f32*)(self + 0x214) = 1.0f;
        self[0x210] = 2;
        self[0x211] = 0;
    }
    func_003D83D0(self + 0x1E4, *(f32*)(self + 0x214));
}
