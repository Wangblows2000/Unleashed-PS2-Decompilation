#include "common.h"
extern "C" s32 func_000FD610(void* p);
extern "C" void func_003432D0(void* p);
extern "C" void func_00343A90(void* p, s32 on);
extern "C" void func_004B0CB0(void* self);
extern "C" void func_004B0C30(u8* self) {
    if ((u8)func_000FD610(self + 0x288)) {
        if (*(void**)(self + 0x2B4)) {
            func_00343A90(*(void**)(self + 0x2B4), 0);
            func_003432D0(*(void**)(self + 0x2B4));
            func_004B0CB0(self);
            if (self[0x60C]) {
                func_00343A90(*(void**)(self + 0x2B4), 1);
                self[0x616] = 1;
            }
        }
    }
}
