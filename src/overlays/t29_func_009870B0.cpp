#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_BEETLE {
    u32 unk0[3];
    CVector_BEETLE(const CVector_BEETLE& o) { func_001F9760(this, &o); }
    virtual ~CVector_BEETLE() {}
    virtual void unk_v1();
};
struct Q { u8 b[0x40]; };
struct R { f32 x, y, z, w; };
extern u8 D_009979B0[];
struct P { u8 u0[0x40]; CVector_BEETLE u40; CVector_BEETLE u50; };
struct E { u8 u0[0x6A8]; s32 u6A8; };
struct O { u8 u0[0x4D0]; u8 u4D0[0x530 - 0x4D0]; R u530; u8 p1[0x594 - 0x540]; void* u594; u8 p2[0x994 - 0x598]; P* u994; u8 p3[0xA3C - 0x998]; E* uA3C[4]; };
extern "C" void func_0039CCF0(void*, void*, Q*, void*);
extern "C" CVector_BEETLE func_001F9D00(const Q&);
extern "C" s32 func_00680488();
extern "C" void func_00992300(E*, const CVector_BEETLE&, R, CVector_BEETLE, CVector_BEETLE, s32);
extern "C" void func_009870B0(O* s) {
    s32 i = 0;
    goto test;
body:
    {
        E** e = &s->uA3C[i];
        if ((*e)->u6A8 == 0) {
            Q q;
            func_0039CCF0(s->u594, D_009979B0, &q, s->u4D0);
            CVector_BEETLE t = func_001F9D00(q);
            R r; r.x = s->u530.x; r.y = s->u530.y; r.z = s->u530.z; r.w = s->u530.w;
            func_00992300(*e, t, r, s->u994->u50, s->u994->u40, func_00680488() % 5 - 2);
            return;
        }
    }
    i++;
test:
    if (i < 4) goto body;
}
