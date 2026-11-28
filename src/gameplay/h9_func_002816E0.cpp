#include "common.h"
extern "C" void func_002826D0(void* out, s32 a1, s32 a2);
extern "C" s32 func_002816E0(u8* self) {
    u8* o = *(u8**)(self + 0xC);
    if ((*(s32*)(o + 0x74) & 0x80) != 0) {
        return *(s32*)(*(u8**)(o + 0x78) + 0x1C);
    }
    if (*(void**)(o + 0x140) != 0) {
        return *(s32*)(o + 0x44);
    }
    s32 t;
    func_002826D0(&t, *(s32*)(self + 0x10), 7);
    return t;
}
