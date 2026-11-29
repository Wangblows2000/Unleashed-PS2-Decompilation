#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct C_0086CAC8 {
    f32 x, y, z;
    C_0086CAC8(const C_0086CAC8& o) { func_001F9760(this, &o); }
    virtual ~C_0086CAC8() {}
};
extern "C" C_0086CAC8 func_00985B10(const C_0086CAC8*, const C_0086CAC8*);
extern "C" f32 func_001F93A0(const C_0086CAC8* v);
struct E { u8 p0[4]; u16 u4; u8 p6[0x1C0 - 6]; C_0086CAC8 u1C0; u8 p1D0[0x1D8 - 0x1D0]; f32 f1D8; };
struct S { u8 p0[0x20]; E* arr[24]; u32 u80; };
extern "C" void func_0099A1D0(E* e);
extern "C" void func_009A1590(S* s, const C_0086CAC8* v, f32 x) {
    for (u32 i = 0; i < 24; i++) {
        if (s->arr[i] && !(s->arr[i]->u4 & 1)) {
            C_0086CAC8 a(s->arr[i]->u1C0);
            C_0086CAC8 b(*v);
            a.y = 0.0f;
            b.y = 0.0f;
            f32 len;
            {
                C_0086CAC8 d = func_00985B10(&b, &a);
                len = func_001F93A0(&C_0086CAC8(d));
            }
            if (len <= 0.5f * (1.5f * (x + s->arr[i]->f1D8))) {
                func_0099A1D0(s->arr[i]);
                s->arr[i] = 0;
                s->u80--;
            }
        }
    }
}
