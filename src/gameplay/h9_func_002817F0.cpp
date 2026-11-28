#include "common.h"
extern "C" void func_002826D0(void* out, s32 a1, s32 a2);
extern "C" f32 func_002817F0(u8* self) {
    u8* o = *(u8**)(self + 0xC);
    if ((*(s32*)(o + 0x74) & 0x40) != 0) {
        return *(f32*)(*(u8**)(o + 0x78) + 0x18);
    }
    if (*(void**)(o + 0x140) != 0) {
        return *(f32*)(o + 0x40);
    }
    f32 t;
    func_002826D0(&t, *(s32*)(self + 0x10), 6);
    return t;
}
