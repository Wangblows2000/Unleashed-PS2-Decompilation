#include "common.h"
extern "C" char* func_00170A40();
extern "C" void func_000DCC90(char*, int);
extern "C" void func_0016E5C0(char*, char*, f32);
extern "C" void func_000D2760(char*, int);
extern "C" void func_0016E2C0(char*, int);
extern "C" int D_00872610;
extern "C" f32 D_00872614;
extern "C" void func_00497220(char* self) {
    char* p = func_00170A40();
    char t[0x10];
    func_000DCC90(t, D_00872610);
    func_0016E5C0(p, t, 0.0f);
    func_000D2760(t, -1);
    if (*(u8*)(p + 0x12C0)) { func_0016E2C0(p, 0);
    *(int*)(self + 0x60) = 0; }
    *(int*)(self + 0x64) = 0;
    *(int*)(self + 0x68) = 0;
    *(f32*)(self + 0x6C) = D_00872614;
}
