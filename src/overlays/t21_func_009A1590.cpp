#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(const CVector_MORAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_MORAY() {}
};
extern "C" CVector_MORAY func_00985B10(const CVector_MORAY*, const CVector_MORAY*);
extern "C" f32 func_001F93A0(const CVector_MORAY* v);
struct E { u8 p0[4]; u16 u4; u8 p6[0x1C0 - 6]; CVector_MORAY u1C0; u8 p1D0[0x1D8 - 0x1D0]; f32 f1D8; };
struct S { u8 p0[0x20]; E* arr[24]; u32 u80; };
extern "C" void func_0099A1D0(E* e);
extern "C" void func_009A1590(S* s, const CVector_MORAY* v, f32 x) {
    for (u32 i = 0; i < 24; i++) {
        if (s->arr[i] && !(s->arr[i]->u4 & 1)) {
            CVector_MORAY a(s->arr[i]->u1C0);
            CVector_MORAY b(*v);
            a.y = 0.0f;
            b.y = 0.0f;
            f32 len;
            {
                CVector_MORAY d = func_00985B10(&b, &a);
                len = func_001F93A0(&CVector_MORAY(d));
            }
            if (len <= 0.5f * (1.5f * (x + s->arr[i]->f1D8))) {
                func_0099A1D0(s->arr[i]);
                s->arr[i] = 0;
                s->u80--;
            }
        }
    }
}
