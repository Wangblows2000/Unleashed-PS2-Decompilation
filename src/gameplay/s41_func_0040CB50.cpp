#include "common.h"
extern "C" f32 func_003D8800(void* p);
extern "C" void func_003D8790(void* p, int a);
extern "C" void func_003D87F0(void* p, f32 f);
extern "C" void func_003D87C0(void* p, int a);
extern "C" void func_003D8750(void* p);
extern "C" void func_0040CB50(char* self) {
    self[0x28E] = 0;
    *(f32*)(self + 0x288) = func_003D8800(self + 0x258);
    for (unsigned i = 0; i < 3; i++) {
        char* e = self + i * 16 + 0x258;
        func_003D8790(e, 1);
        func_003D87F0(e, *(f32*)(self + 0x288));
        func_003D87C0(e, 0);
        func_003D8750(e);
    }
}
