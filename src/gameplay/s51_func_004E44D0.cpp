#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(void*, int);
extern int D_0087399C;
extern "C" void func_004E44D0(char* self, int a, f32 x, f32 y) {
    if (D_0087399C < 0x20) {
        func_000DB420(self + (D_0087399C << 5) + 0x70, a);
        { int j = D_0087399C << 5; *(f32*)(j + (int)self + 0x80) = x; }
        { int j = D_0087399C << 5; *(f32*)(j + (int)self + 0x84) = y; }
        D_0087399C++;
    }
}
