#include "common.h"
extern "C" int D_0087F7B0[];
extern "C" void func_003EAD00(void*, int, void*);
extern "C" void func_0024AD80(void*, int);
extern "C" void func_003EB490(char* s, f32 dt) {
    func_003EAD00(s + 0x2E70, 2, s);
    if (!(dt <= 0.0f)) {
        if (D_0087F7B0[0] == 0x3A) func_0024AD80(s, 0x141FAE);
    }
}
