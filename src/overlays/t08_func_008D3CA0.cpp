#include "common.h"
extern "C" s32 func_00278A50(void*);
extern "C" void func_008DD1A0(void*, s32);
extern "C" s32 func_008D3CA0(u8* self) {
    if (func_00278A50(self) != 0) {
        func_008DD1A0(self + 0xAB0, 0x10);
        *(u8*)(self + 0xA1A) = 1;
        return 1;
    }
    return 0;
}
