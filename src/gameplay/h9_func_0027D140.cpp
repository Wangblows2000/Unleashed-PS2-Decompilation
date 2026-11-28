#include "common.h"
extern "C" void func_0027D4F0(void* a0, void* a1, s32 a2);
extern "C" void func_0027D140(u8* self) {
    self[0x25] = 0;
    void* a1 = *(void**)(*(u8**)(self + 0x40) + *(s32*)(self + 0x54) * 4);
    func_0027D4F0(self, a1, 3);
}
