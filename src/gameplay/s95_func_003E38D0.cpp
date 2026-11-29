#include "common.h"
extern "C" char D_007F48F0[];
extern "C" char D_007F48A0[];
extern "C" void func_00681230(void* d, void* f, void* a, int n);
extern "C" int func_002173B0(void* a, void* b);
extern "C" int func_003E43E0(void* self, int i);
extern "C" void func_003E2B80(void* self);
extern "C" void func_003E1200(void* self);
extern "C" void* func_00364F90();
extern "C" void func_00365470(void* a, int b);
extern "C" void func_003E38D0(u8* self) {
    int k = *(int*)(self + 0x918);
    char buf[0x20];
    func_00681230(buf, D_007F48F0, D_007F48A0, k + 1);
    if (func_002173B0(self + 0x4FC, buf)) {
        if (func_003E43E0(self, k) == 2) {
            func_003E2B80(self);
        } else {
            func_003E1200(self);
            self[0x928] = 1;
            if (self[0x928]) {
                *(s32*)(self + 0x924) += 1;
            } else {
                *(s32*)(self + 0x924) -= 1;
            }
            func_00365470(func_00364F90(), 8);
        }
    }
}
