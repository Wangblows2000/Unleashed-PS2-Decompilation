#include "common.h"
extern "C" s32 func_0039CC10(void* self);
extern "C" void* func_0039CD70(void* self, s32 a1);
extern "C" f32 func_0025ADE0(char* self) {
    if (func_0039CC10(self) != 0) {
        char* p = (char*)func_0039CD70(self, *(s32*)(self + 0x108));
        return (f32)*(s16*)(p + 6);
    }
    return 0.0f;
}
