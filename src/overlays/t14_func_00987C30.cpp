#include "common.h"
struct O { u8 p0[0xC8]; f32 uC8; u8 p1[0xA9C - 0xCC]; f32 uA9C; u8 p2[0x11F0 - 0xAA0]; s32 u11F0; };
extern "C" f32 func_00987D50(O*);
extern "C" void* func_001ED970(void*);
extern "C" void func_003CA780(void*, f32);
extern "C" void* D_00872F48;
extern "C" void func_00987C30(O* s, f32 x) {
    s32 tab[3] = { 0, 1, 2 };
    f32 m = func_00987D50(s);
    if (!(x < m)) {
        x = m;
    } else if (x <= 0.0f) {
        x = 0.0f;
    }
    u32 i = x / s->uA9C;
    s->u11F0 = tab[2 - i];
    s->uC8 = x;
    f32 r = s->uC8 / func_00987D50(s);
    func_003CA780(func_001ED970(D_00872F48), r);
}
