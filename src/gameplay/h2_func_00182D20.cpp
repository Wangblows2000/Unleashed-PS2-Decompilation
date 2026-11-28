#include "common.h"
extern "C" void func_00166F20(void* a, s32 b);
extern "C" void func_00166FD0(void* a, s32 b);
extern "C" void func_00167040(void* a, s32 b);
extern "C" void func_000D6BF0(void* a);
extern "C" void func_00182D20(u8* self) {
    if (self == 0) {
        return;
    }
    func_00166F20(self + 0x20, -1);
    func_00166FD0(self + 0x10, -1);
    func_00167040(self, -1);
    func_000D6BF0(self);
}
