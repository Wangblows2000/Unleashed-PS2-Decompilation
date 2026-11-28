#include "common.h"
extern u8 D_0084B4B0[];
extern u8 D_0084BD20[];
extern u8 D_00854CF0[];
extern "C" void func_00163E30(void*);
extern "C" void func_00176C80(void*, s32);
extern "C" void* func_0035D6D0(char* self) {
    func_00163E30(self);
    *(void**)self = D_0084B4B0;
    *(void**)self = D_0084BD20;
    *(u64*)(self + 0x60) = 0;
    *(void**)self = D_00854CF0;
    *(u8*)(self + 0x68) = 0;
    func_00176C80(self, 1);
    func_00176C80(self, 3);
    return self;
}
