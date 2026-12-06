#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_KEEPER { f32 x, y, z; CVector_KEEPER() {} CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); } virtual ~CVector_KEEPER() {} };
struct Q { s32 a[16]; };
struct S { u8 p0[0x520]; u8 u520[0x10]; u8 u530[0x10]; };
extern "C" Q func_001F8A30(const void*);
extern "C" CVector_KEEPER func_001F9C80(const Q&);
extern "C" CVector_KEEPER func_00984C20(s32, const void*);
extern "C" CVector_KEEPER func_001F93C0(CVector_KEEPER);
extern "C" void func_001FA2C0(Q*, s32);
extern "C" CVector_KEEPER func_00984C10(const Q&, const CVector_KEEPER&);
extern "C" f32 func_001F96E0(const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" u8 func_00984B00(S* s, s32 a1, f32 dt) {
    CVector_KEEPER c100 = func_001F9C80(func_001F8A30(s->u530));
    CVector_KEEPER cF0 = func_001F93C0(CVector_KEEPER(func_00984C20(a1, s->u520)));
    Q qB0;
    func_001FA2C0(&qB0, (s32)(182.04444885f * (dt / 2.0f)));
    CVector_KEEPER cA0 = func_00984C10(qB0, c100);
    f32 d = func_001F96E0(c100, cF0);
    return d >= func_001F96E0(c100, cA0);
}
