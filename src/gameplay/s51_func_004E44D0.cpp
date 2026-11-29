#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void*, int);
extern int D_0087399C;
extern "C" void func_004E44D0(char* self, int a, f32 x, f32 y) {
    if (D_0087399C < 0x20) {
        func_000DB420(self + (D_0087399C << 5) + 0x70, a);
        { int j = D_0087399C << 5; *(f32*)(j + (int)self + 0x80) = x; }
        { int j = D_0087399C << 5; *(f32*)(j + (int)self + 0x84) = y; }
        D_0087399C++;
    }
}
