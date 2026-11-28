#include "common.h"
extern "C" void func_00297BE0(u8* self, s32 k);
extern "C" void func_00298C10(u8* self);
extern "C" void func_00298AB0(u8* self, u8 v) {
    if (*(u8*)(self + 0x1C0) != v) {
        *(u8*)(self + 0x1C0) = v;
        *(u8*)(self + 0x22C) = 0;
        func_00297BE0(self, 2);
        if (*(u8*)(self + 0x1C0) == 0) {
            func_00298C10(self);
        }
    }
}
