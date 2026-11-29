#include "common.h"
extern "C" void func_0031E1D0(void*, void*, int, int, int);
extern "C" void func_002AF2C0(void*, f32);
extern "C" void func_002AF310(void*);
extern "C" int func_003EB3C0(void*);
extern "C" void func_003EB490(void*, f32);
extern "C" int func_003EB3B0(void*);
extern "C" void func_003EB480(void*, f32);
extern "C" void func_002676B0(void*, int, void*);
extern "C" int func_00250C80(char* p, char* q) {
    if (*(int*)(p + 0xF70)) {
        func_0031E1D0(p + 0xE30, p, 0, 1, 1);
        *(int*)(p + 0x5F8) = 0;
    }
    func_002AF2C0(p + 0x1BA0, 0.0f);
    func_002AF310(p + 0x1BA0);
    char* r = p + 0x1CA0;
    func_002AF2C0(r, 0.0f);
    func_002AF310(r);
    p[0x38C] = 0;
    if (func_003EB3C0(p + 0x2E70)) {
        func_003EB490(p, 0.0f);
    } else if (func_003EB3B0(p + 0x2E70)) {
        func_003EB480(p, 0.0f);
    }
    func_002676B0(p + 0xA50, 0x19, p);
    if (*(int*)(q + 0x10)) p[0x387] = 0;
    return 1;
}
