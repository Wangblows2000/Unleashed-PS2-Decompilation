#include "common.h"
extern "C" void func_000DAB50(void*);
extern "C" void func_00525710(int, int, int, int);
extern "C" void* func_000DA3B0(void*);
extern "C" void func_005256E0(void*, int);
extern "C" void func_00525760(int, int);
extern "C" void func_00525A30(int, void*, int, f32);
extern "C" void func_00525EC0();
extern "C" void func_004BD160(char* s) {
    if (*(u8*)(s + 0x2C4)) {
        func_000DAB50(s + 0x2C);
        func_00525710(1, 0, 1, 1);
        for (int i = 0; i < 8; i++) {
            func_005256E0(func_000DA3B0(s + 0x2C), i);
            func_00525760(2, 0);
            func_00525A30(1, s + 0x44 + i * 0x50, 4, -1.0f);
            func_00525EC0();
        }
    }
}
