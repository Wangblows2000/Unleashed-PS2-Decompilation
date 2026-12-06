#include "common.h"
struct CVector_DRAGOON { f32 x, y, z; CVector_DRAGOON() {} virtual ~CVector_DRAGOON() {} };
extern "C" void func_001FA490(void* d, const void* s);
struct Q { u8 b[0x40]; Q(const Q& o) { func_001FA490(this, &o); } };
extern "C" const Q D_007C2DE0;
extern u8 D_007C2DD0[];
struct S {
    u8 p0[0x520]; CVector_DRAGOON u520; u8 p1[0x9A4 - 0x530]; f32 u9A4; f32 u9A8; f32 u9AC;
    u8 p2[0xBA0 - 0x9B0]; CVector_DRAGOON uBA0; u8 p5[0xBF0 - 0xBB0]; f32 uBF0; f32 uBF4; u8 p3[0xC04 - 0xBF8]; f32 uC04;
    u8 p4[0xF18 - 0xC08]; f32 uF18;
};
extern "C" void func_001F9F90(Q*, f32);
extern "C" CVector_DRAGOON func_00985890(const CVector_DRAGOON&, const CVector_DRAGOON&);
extern "C" CVector_DRAGOON func_001FA590(const Q&, const CVector_DRAGOON&);
extern "C" void func_009857A0(S*, void*);
extern "C" void func_0098EAA0(S* s, s32 a, s32 b) {
    f32 t = s->uBF0;
    Q m(D_007C2DE0);
    func_001F9F90(&m, s->u9A4);
    func_00985890(s->u520, s->uBA0);
    s->u520.x += s->u9AC + (s->u9A8 + t);
    s->u520.y += s->uBF4 + s->uF18;
    func_00985890(s->u520, func_001FA590(m, s->u520));
    if (a) func_009857A0(s, D_007C2DD0);
    if (b && s->uF18 < 0.0f) s->uF18 += s->uC04;
}
