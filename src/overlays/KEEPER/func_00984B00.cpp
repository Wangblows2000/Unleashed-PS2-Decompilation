#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct C_0086FC70 { f32 x, y, z; C_0086FC70() {} C_0086FC70(const C_0086FC70& o) { func_001F9760(this, &o); } virtual ~C_0086FC70() {} };
struct Q { s32 a[16]; };
struct S { u8 p0[0x520]; u8 u520[0x10]; u8 u530[0x10]; };
extern "C" Q func_001F8A30(const void*);
extern "C" C_0086FC70 func_001F9C80(const Q&);
extern "C" C_0086FC70 func_00984C20(s32, const void*);
extern "C" C_0086FC70 func_001F93C0(C_0086FC70);
extern "C" void func_001FA2C0(Q*, s32);
extern "C" C_0086FC70 func_00984C10(const Q&, const C_0086FC70&);
extern "C" f32 func_001F96E0(const C_0086FC70&, const C_0086FC70&);
extern "C" u8 func_00984B00(S* s, s32 a1, f32 dt) {
    C_0086FC70 c100 = func_001F9C80(func_001F8A30(s->u530));
    C_0086FC70 cF0 = func_001F93C0(C_0086FC70(func_00984C20(a1, s->u520)));
    Q qB0;
    func_001FA2C0(&qB0, (s32)(182.04444885f * (dt / 2.0f)));
    C_0086FC70 cA0 = func_00984C10(qB0, c100);
    f32 d = func_001F96E0(c100, cF0);
    return d >= func_001F96E0(c100, cA0);
}
