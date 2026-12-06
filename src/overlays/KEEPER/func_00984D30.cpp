#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_KEEPER { f32 x, y, z; CVector_KEEPER() { func_001F94C0(this); } CVector_KEEPER(int) {} virtual ~CVector_KEEPER() {} };
struct Q { f32 m[16]; };
struct S { u8 p0[0x520]; u8 u520[0x10]; u8 u530[0x10]; u8 p1[0xD30 - 0x540]; u8 uD30[0x40]; u8 uD70[0x10]; };
extern char D_007C2DE0[];
extern "C" CVector_KEEPER func_00984C20(const void*, const void*);
extern "C" CVector_KEEPER func_00984890(const void*, const void*);
extern "C" void func_001FA490(Q*, const void*);
extern "C" void func_001F9E80(Q*, const void*);
extern "C" CVector_KEEPER func_001F9C80(const Q*);
extern "C" void func_00278C80(f32, f32, f32, S*, const void*, const void*);
extern "C" void func_00984D30(S* s) {
    CVector_KEEPER o;
    func_00984890(&o, &func_00984C20(s->u520, s->uD30));
    Q q;
    o.y = 0.0f;
    func_001FA490(&q, D_007C2DE0);
    func_001F9E80(&q, s->u530);
    func_00984890(s->uD70, &func_001F9C80(&q));
    func_00278C80(0.1f, 4.0f, 10.0f, s, &o, s->uD70);
}
