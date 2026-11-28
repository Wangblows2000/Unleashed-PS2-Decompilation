#include "common.h"
struct V16 { char b[16] __attribute__((aligned(16))); };
extern "C" void func_00521160(void*, int, f32, f32, f32);
extern "C" void func_00521B10(void*, int);
extern "C" void func_005290F0(f32, f32);
extern "C" void func_0029D710(char* p, int a1, f32 x, f32 y) {
    char tmp[0x40] __attribute__((aligned(16)));
    *(f32*)(p + 0xA4) = y;
    *(f32*)(p + 0xA8) = x;
    if (a1 == 0) {
        *(f32*)(p + 0xD4) = *(f32*)(p + 0xA4);
        *(f32*)(p + 0xD8) = *(f32*)(p + 0xA8);
    }
    func_00521160(tmp, *(int*)(p + 0x9C), *(f32*)(p + 0xA0), *(f32*)(p + 0xA4), *(f32*)(p + 0xA8));
    func_00521B10(tmp, 0);
    func_005290F0(*(f32*)(p + 0xA4), *(f32*)(p + 0xA8));
}
