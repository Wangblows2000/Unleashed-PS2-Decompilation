#include "common.h"
extern "C" void func_001FA490(void* dst, void* src);
extern "C" void func_0038AED0(u8* self, void* a1, u8 a2) {
    func_001FA490(self + 0x150, a1);
    func_001FA490(self + 0x190, a1);
    *(u8*)(self + 0x1D7) = a2;
}
