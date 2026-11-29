#include "common.h"
extern "C" f32 func_0035BDC0(f32, f32);
extern "C" void func_003D82B0(void*, int);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D82C0(void*, int);
extern "C" void func_003D82F0(void*, int);
extern "C" void func_004124B0(char* self, f32 a) {
    f32 t = *(f32*)(self + 0x21C);
    if (t > 0.0f) {
        a = func_0035BDC0(a + *(f32*)(self + 0x22C), 1.0f);
    } else if (t < 0.0f) {
        a = func_0035BDC0(1.0f + (a - func_0035BDC0(*(f32*)(self + 0x22C), 1.0f)), 1.0f);
    }
    func_003D82B0(self + 0x1F0, 0);
    func_003D83D0(self + 0x1F0, a);
    func_003D82C0(self + 0x1F0, 0);
    func_003D82F0(self + 0x1F0, 0);
}
