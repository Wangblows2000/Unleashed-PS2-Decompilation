#include "common.h"
extern "C" char D_007FCC18[];
extern "C" char D_007FCC28[];
extern "C" char D_007FCC10[];
extern "C" char D_007FCBF0[];
extern "C" char D_007FCC00[];
extern "C" char D_007FCBE8[];
extern "C" char D_007FCC48[];
extern "C" char D_007FCC58[];
extern "C" char D_007FCC38[];
extern "C" void func_0046BAA0(void* a);
extern "C" void* func_00364F90();
extern "C" s32 func_00367270(void* a, int b);
extern "C" s32 func_0046DA20(void* a);
extern "C" s32 func_00681230(void* d, void* f);
extern "C" void func_00218530(void* a, void* b);
extern "C" void func_0046BBA0(char* self) {
    func_0046BAA0(self);
    if (*(int*)(self + 0x58) == 3) {
        if (func_00367270(func_00364F90(), 9)) {
            char b[0x20];
            if ((func_0046DA20(self) & 0xFF) == 0) func_00681230(b, D_007FCC18);
            else func_00681230(b, D_007FCC28);
            func_00218530(self + 0x24C, b);
            func_00218530(self + 0x24C, D_007FCC10);
        }
    }
    if (*(int*)(self + 0x58) == 1) {
        if (func_00367270(func_00364F90(), 2)) {
            char b[0x20];
            if ((func_0046DA20(self) & 0xFF) == 0) func_00681230(b, D_007FCBF0);
            else func_00681230(b, D_007FCC00);
            func_00218530(self + 0x24C, b);
            func_00218530(self + 0x24C, D_007FCBE8);
        }
    }
    if (*(int*)(self + 0x58) == 2) {
        if (func_00367270(func_00364F90(), 10)) {
            char b[0x20];
            if ((func_0046DA20(self) & 0xFF) == 0) func_00681230(b, D_007FCC48);
            else func_00681230(b, D_007FCC58);
            func_00218530(self + 0x24C, b);
            func_00218530(self + 0x24C, D_007FCC38);
        }
    }
}
