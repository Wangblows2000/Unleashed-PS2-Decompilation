#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_BEETLE {
    f32 x, y, z;
    CVector_BEETLE(const CVector_BEETLE& o) { func_001F9760(this, &o); }
    virtual ~CVector_BEETLE() {}
    virtual void unk_v1();
};
struct R { f32 x, y, z, w; };
struct UnkMtx44 { f32 m[4][4]; };
struct O {
    u8 p0[0x4D0]; UnkMtx44 u4D0; u8 p1[0x520 - 0x510]; CVector_BEETLE u520; R u530;
    u8 p2[0x660 - 0x540]; u8 u660[0x10]; R u670; u8 p3[0x690 - 0x680]; s32 u690; s32 u694; s32 u698;
};
struct T { u8 p0[0x5C]; O* u5C; };
extern "C" s32 func_00680488();
extern "C" s32 func_00992680(O*, s32);
extern "C" void func_001F92E0(CVector_BEETLE*, void*);
extern "C" void func_001F8830(R*, R*);
extern "C" void func_001FA0A0(UnkMtx44*);
extern "C" void func_001FA0B0(UnkMtx44*, CVector_BEETLE*);
extern "C" void func_001F9E80(UnkMtx44*, R*);
extern "C" void func_0023B010(O*, UnkMtx44*);
extern "C" void BossEggBeetleDice_CStateRotate_vfunc05_BEETLE(T* s) {
    O* o = s->u5C;
    if (o->u690 < 0) {
        o->u694++;
        if (s->u5C->u694 > 10) {
            s32 r;
            if (s->u5C->u698 >= 2) r = func_00680488() % 75 + 25;
            else if (s->u5C->u698 < -1) r = func_00680488() % 75;
            else r = func_00680488() % 100;
            if (r < 25) s->u5C->u690 = 0;
            else if (r < 50) s->u5C->u690 = 2;
            else if (r < 75) s->u5C->u690 = 3;
            else if (r < 100) s->u5C->u690 = 1;
            s->u5C->u694 = 0;
        }
    } else {
        s->u5C->u690 = func_00992680(o, o->u690);
    }
    O* p = s->u5C;
    CVector_BEETLE v(p->u520);
    R a; a.x = p->u530.x; a.y = p->u530.y; a.z = p->u530.z; a.w = p->u530.w;
    R b; b.x = p->u670.x; b.y = p->u670.y; b.z = p->u670.z; b.w = p->u670.w;
    func_001F92E0(&v, p->u660);
    v.y += 1.0f;
    func_001F8830(&b, &a);
    func_001FA0A0(&p->u4D0);
    func_001FA0B0(&p->u4D0, &v);
    func_001F9E80(&p->u4D0, &b);
    func_0023B010(p, &p->u4D0);
}
