#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_KEEPER { f32 x, y, z; CVector_KEEPER() { func_001F94C0(this); } CVector_KEEPER(int) {} virtual ~CVector_KEEPER() {} };
struct Q { f32 m[16]; };
struct S { u8 p0[0x520]; u8 u520[0x10]; u8 u530[0x10]; u8 p1[0xD70 - 0x540]; u8 uD70[0x10]; u8 p2[0x1190 - 0xD80]; u8 u1190[0x10]; };
extern char D_007C2DE0[];
extern "C" CVector_KEEPER func_00984C20(const void*, const void*);
extern "C" CVector_KEEPER func_00984890(const void*, const void*);
extern "C" void func_001FA490(Q*, const void*);
extern "C" void func_001F9E80(Q*, const void*);
extern "C" CVector_KEEPER func_001F9C80(const Q*);
extern "C" void func_00278C80(f32, f32, f32, S*, const void*, const void*);
extern "C" void func_00984C30(S* s, f32 a, f32 b, f32 c) {
    CVector_KEEPER o;
    func_00984890(&o, &func_00984C20(s->u1190, s->u520));
    Q q;
    o.y = 0.0f;
    func_001FA490(&q, D_007C2DE0);
    func_001F9E80(&q, s->u530);
    func_00984890(s->uD70, &func_001F9C80(&q));
    func_00278C80(a, b, c, s, &o, s->uD70);
}
