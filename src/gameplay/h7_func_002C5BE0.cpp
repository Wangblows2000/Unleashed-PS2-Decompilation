#include "common.h"
extern "C" void func_0069A388(s32 a0, u32 a1);
extern "C" void func_00698880(u32 a0, u32 a1);
extern "C" void func_002C5BE0(u8* self, u32 a1) {
    if (*(u16*)(self + 8) & 2) {
        func_0069A388(*(s32*)self, a1 & 0xFF);
    } else {
        func_00698880((*(s32*)self + 1) & 0xFF, a1 & 0xFF);
    }
}
