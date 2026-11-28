#include "common.h"
struct S { u8 p0[0xA50]; s32 uA50; u8 p1[0xC80 - 0xA54]; s32 uC80; u8 p2[0xDC0 - 0xC84]; f32 fDC0; };
extern "C" u8* func_002EFB60();
extern "C" f32 func_0098D430(S*);
extern "C" f32 func_0098C880(S* s) {
    f32 r = 0.0f;
    if (s->fDC0 < func_0098D430(s)) {
        if (s->uC80 != 1) {
            switch (s->uA50) {
            case 0: r = 60.0f * *(f32*)(func_002EFB60() + 0x10); break;
            case 1: r = 60.0f * *(f32*)(func_002EFB60() + 0x14); break;
            case 2: r = 60.0f * *(f32*)(func_002EFB60() + 0x18); break;
            }
        }
    }
    return r;
}
