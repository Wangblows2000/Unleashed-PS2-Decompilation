#include "common.h"
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, bool);
extern "C" s32 func_002C5C30(s32, s32, s32, bool);
extern "C" s32 func_009896B0(u8* s, s32 id, s32 mode, void* p) {
    s32 r = 0;
    bool b = false;
    if (id == 0x1524AE || id == 0x1624AE) b = true;
    switch (mode) {
    case 0:
        r = func_002C5C30(id, 0, 0, b);
        break;
    case 1:
        p = s + 0x520;
        break;
    case 2:
        p = s + 0x1040;
        break;
    }
    if (mode != 0) r = func_002C5D30(id, p, 0.0f, 0, b);
    return r;
}
