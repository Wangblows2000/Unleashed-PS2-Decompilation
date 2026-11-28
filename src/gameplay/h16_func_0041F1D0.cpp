#include "common.h"
struct H16F1D0 { u8 a[4]; u16 flags; u8 b[0x170 - 6]; f32 val; };
extern "C" void func_0041F1D0(H16F1D0* s, f32 x) {
    s->val = s->val - x;
    if (s->val <= 0.0f) {
        s->flags = (u16)(s->flags | 1);
    }
}
