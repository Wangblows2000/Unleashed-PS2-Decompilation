#include "common.h"
extern "C" s32 func_001F8160(s32 a0);
extern "C" void func_002F9500(s32 a0);
extern "C" void func_003C5480(u8* self) {
    if (func_001F8160(*(s32*)(self + 0x1A8))) {
        func_002F9500(*(s32*)(self + 0x1A8));
        *(u8*)(self + 0x294) = 1;
        *(u8*)(self + 0x295) = 0;
    }
}
