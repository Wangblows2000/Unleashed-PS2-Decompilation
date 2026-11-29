#include "common.h"
extern "C" s32 D_00873108;
extern "C" s32 func_008D0EC0(u8*);
extern "C" s32 func_008D0E80(u8* self) {
    if (D_00873108 != 0) {
        *(u16*)(self + 4) |= 1;
        return 0;
    }
    return func_008D0EC0(self);
}
