// near miss: 19/22, null-check beqz+nop becomes beql to jr with addiu
#include "common.h"
extern "C" u8* D_00872CE8;
struct A1 { s32 a; s32 b; };
extern "C" s32 func_0038D3E0(u8* self, A1* m) {
    s32 r = 1;
    if (m->a != 0) return r;
    u8* p = *(u8**)(D_00872CE8 + 0x6F8);
    if (p != 0) {
        s32 t = m->b;
        if (t == 0) {
            *(f32*)(self + 0x1E0) = *(f32*)(p + 0x350);
            *(s32*)(self + 0x1E4) = 1;
        } else if (t == 1) {
            *(s32*)(self + 0x1E4) = 0;
        }
    }
    return r;
}
