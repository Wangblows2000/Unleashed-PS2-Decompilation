#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct C_0086CAC8 {
    f32 x, y, z;
    C_0086CAC8(const C_0086CAC8& o) { func_001F9760(this, &o); }
    virtual ~C_0086CAC8() {}
};
struct T { u8 p0[4]; u16 h4; };
struct S {
    u8 p0[0xCE8]; void* pCE8; u8 pCEC[0xD04 - 0xCEC]; T* pD04; u8 pD08[0xD60 - 0xD08];
    C_0086CAC8 vD60; s32 wD70;
};
extern "C" C_0086CAC8 D_007C2DD0;
extern "C" f32 D_009A5940[];
extern "C" s32 func_00999500(T*, C_0086CAC8*);
extern "C" C_0086CAC8 func_00984220(C_0086CAC8*, const C_0086CAC8*);
extern "C" C_0086CAC8 func_00985B10(const C_0086CAC8*, const C_0086CAC8*);
extern "C" f32 func_001F93A0(C_0086CAC8*);
extern "C" void func_009A1390(void*, C_0086CAC8*, f32, f32);
extern "C" void func_0098C470(S* s) {
    if (s->pD04 == 0) return;
    if (s->pD04->h4 & 1) return;
    C_0086CAC8 v(D_007C2DD0);
    if (func_00999500(s->pD04, &v) == 1) {
        if (s->wD70 == 1) {
            s->wD70 = 0;
            func_00984220(&s->vD60, &v);
            func_009A1390(s->pCE8, &v, 1.0f, 10.0f);
        } else {
            C_0086CAC8 a(s->vD60);
            C_0086CAC8 b(v);
            a.y = 0.0f;
            b.y = 0.0f;
            f32 l = func_001F93A0(&C_0086CAC8(func_00985B10(&a, &b)));
            if (l > 1.3f * D_009A5940[0]) {
                func_00984220(&s->vD60, &v);
                func_009A1390(s->pCE8, &v, 1.3f, 10.0f);
            }
        }
    }
}
