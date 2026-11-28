#include "common.h"
extern "C" u8* func_00420340(void);
extern "C" void func_00365880(void* self, s32 a, s32 b) {
    u8* p = func_00420340();
    *(s32*)(p + 0x545C) = a;
    p = func_00420340();
    *(s32*)(p + 0x5460) = b;
}
