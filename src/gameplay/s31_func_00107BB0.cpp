#include "common.h"
struct E { int a, b, c, d; };
struct S107BB0 {
    char p0[0x50];
    int f50, f54;
    char p58[8];
    int f60, f64, f68;
    char p6c[4];
    E e1[10];
    char p110[0x110 - 0x70 - 0xA0];
};
extern "C" void func_00107BB0(char* self) {
    *(int*)(self + 0x50) = 0;
    *(int*)(self + 0x54) = 0;
    *(int*)(self + 0x1D8) = 1;
    *(int*)(self + 0x60) = 0;
    *(int*)(self + 0x64) = 0;
    *(int*)(self + 0x68) = 0;
    for (u32 i = 0; i < 10; i++) {
        char* e = self + i * 16;
        *(int*)(e + 0x70) = 0;
        *(int*)(e + 0x74) = 0;
        *(int*)(e + 0x78) = 0;
        *(int*)(e + 0x110) = 0;
        *(int*)(e + 0x114) = 0;
        *(int*)(e + 0x118) = 0;
        *(f32*)(self + i * 4 + 0x1B0) = (f32)i / 9.0f;
    }
    *(f32*)(self + 0x1DC) = 20.0f;
}
