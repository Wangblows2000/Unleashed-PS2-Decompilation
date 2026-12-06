// near miss: 11/26, call test polarity inverted; r=0 lands in beql delay slot
#include "common.h"
extern "C" s32 func_00278A50(void* a, void* b);
extern "C" s32 func_009413C0(u8* s, u8* o) {
    s32 r;
    if (!func_00278A50(s, o)) return 0;
    r = 1;
    if (*(s32*)(s + 0xC30) != r) {
        if (*(s32*)(s + 0xC34) != 0) { *(s32*)(o + 0x10) = r; } else { *(s32*)(o + 0x10) = 3; }
    } else {
        r = 0;
    }
    return r;
}
