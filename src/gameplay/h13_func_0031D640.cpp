#include "common.h"
extern "C" void func_00527A30(void*, s32, s32);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_0031D640(void* self, u8* s, u8* q) {
    func_00527A30(s + 0x20, *(s32*)(q + 4), *(s32*)s);
    func_001FA490(self, s + 0x20);
}
