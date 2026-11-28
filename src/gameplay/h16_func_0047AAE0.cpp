#include "common.h"
extern "C" void func_00407190(void* p, s32 a, s32 b);
extern "C" void func_000FEAD0(void* p, void* s);
extern "C" void func_0047AAE0(u8* self, u8* s) {
    s32 a = ((*(s32*)s & 1) != 0) ? *(s32*)(s + 8) : ((s32)s + 1);
    func_00407190(self + 0x400, a, 0);
    func_000FEAD0(self + 0x428, s);
}
