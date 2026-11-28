#include "common.h"
extern "C" u8* func_0039CD70(void* self, s32 a);
extern "C" void func_0039C070(u8* self, f32 f) {
    f32 f20 = (f32)*(s16*)(func_0039CD70(self, *(s32*)(self + 0x108)) + 4);
    func_0039CD70(self, *(s32*)(self + 0x108));
    *(f32*)(self + 0x110) = f20 + f;
}
