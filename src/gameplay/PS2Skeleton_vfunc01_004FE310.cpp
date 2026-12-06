#include "common.h"
struct P { int a0; int a4; int a8; int c; int d; int e; int f; };
struct S { char p[8]; P* q; int c; int d; int e; char r[4]; int f; int g; char t[0x14E0]; char b; };
extern "C" void func_000E37F0(void*, f32);
extern int D_00872834;
extern "C" void PS2Skeleton_vfunc01(S* s) {
    P* p = s->q;
    p->a4 = 0x200;
    p->a8 = 0x1C0;
    s->q->e = 0x3C;
    s->q->c = s->q->e;
    s->q->d = s->q->e;
    s->q->f = s->q->d / s->q->c;
    s->q->a0 = D_00872834;
    func_000E37F0(s->q, 1.2311481f);
    s->c = 0;
    s->d = 0;
    s->e = 0;
    s->f = 0;
    s->g = 0;
    s->b = 0;
}
/* PS2Skeleton_vfunc01 was func_004FE310 (address 0x004FE310); evidence: analysis/naming/names.csv */
