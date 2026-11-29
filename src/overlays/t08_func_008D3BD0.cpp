#include "common.h"
extern "C" s32 func_00278A50(void*);
extern "C" s32 func_008D3BD0(u8* self, u8* msg) {
    if (func_00278A50(self) == 0 || *(u8*)(self + 0xA1F) == 0 || *(u8*)(self + 0xA0D) == 0) {
        *(s32*)(msg + 0x10) = 0;
        return 0;
    }
    if (*(u8*)(self + 0xA18) == 1 || *(u8*)(self + 0xA16) == 1) {
        *(s32*)(msg + 0x10) = 1;
    } else {
        *(s32*)(msg + 0x10) = 3;
    }
    return 1;
}
