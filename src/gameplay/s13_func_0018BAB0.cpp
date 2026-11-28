#include "common.h"
extern "C" int func_0018FD90(void*);
extern "C" int func_00167650(int);
extern "C" void func_0016EB80(void*, int, int);
extern "C" void func_00178820(int, int);
extern "C" void func_0018BC80(void*);
extern "C" void func_0018BAB0(char* self) {
    if (func_0018FD90(self)) {
        if (*(u8*)(self + 0x380)) {
            func_0016EB80(self, func_00167650(*(int*)(self + 0x4A4)), 1);
        } else {
            func_0016EB80(self, func_00167650(*(int*)(self + 0x49C)), 1);
        }
        func_00178820(*(int*)(self + 0x37C), 0x1E);
        func_0018BC80(self);
    }
}
