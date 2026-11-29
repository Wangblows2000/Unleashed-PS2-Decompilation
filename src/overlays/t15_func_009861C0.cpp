#include "common.h"
struct Q { f32 x, y, z, w; };
struct E { u8 p0[0x10]; Q q; u8 p20[0x10]; };
struct T { E e[1]; };
struct P { u8 p0[0xF0]; T* tF0; };
struct S { u8 p0[0x594]; P* p594; u8 p598[0xA64 - 0x598]; f32 fA64; f32 fA68; };
extern "C" s32 D_009A3720[];
extern "C" s32 func_0039CCA0(P*, s32);
extern "C" void func_00517780(Q*, s32, f32, f32, f32);
extern "C" void func_00516E70(Q*, const Q*, const Q*);
extern "C" void func_00516EF0(Q*, const Q*);
extern "C" void func_009861C0(S* s) {
    P* p = s->p594;
    if (p == 0) return;
    T* t = p->tF0;
    if (t == 0) return;
    Q* e = &t->e[func_0039CCA0(p, D_009A3720[0])].q;
    Q q1;
    func_00517780(&q1, (s32)(182.04444f * s->fA64), 0.0f, 0.0f, -1.0f);
    Q q2;
    func_00517780(&q2, (s32)(182.04444f * s->fA68), 0.0f, 1.0f, 0.0f);
    Q q3;
    func_00516E70(&q3, &q2, &q1);
    func_00516EF0(&q3, &q3);
    func_00516E70(e, &q3, e);
    func_00516EF0(e, e);
}
