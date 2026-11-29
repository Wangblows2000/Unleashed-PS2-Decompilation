#include "common.h"
extern "C" s32 func_00278A50(void*);
extern "C" s32 func_008D3AC0(u8* self, u8* msg) {
    if (func_00278A50(self) == 0) {
        return 0;
    }
    s32 t = *(s32*)(msg + 0x10);
    if (t != 1) return 1;
    *(s32*)(self + 0xA5C) = t;
    return 1;
}
