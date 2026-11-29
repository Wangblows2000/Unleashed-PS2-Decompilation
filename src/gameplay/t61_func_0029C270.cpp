#include "common.h"
extern "C" s32 D_0087318C;
extern "C" void func_0029C310(u32 m);
struct Q { char pad[0x40]; u32 f40; char pad2[8]; u32 f4C; };
struct P { s32 type; Q* q; };
struct S { char pad[0x1C]; P* p; };
extern "C" void func_0029C270(S* s) {
    if (D_0087318C) {
        P* p = s->p;
        u32 fl;
        u32* q = 0;
        switch (p->type) {
        case 0x400:
            fl = p->q->f4C;
            q = &p->q->f40;
            break;
        case 0x800:
            fl = p->q->f4C;
            q = &p->q->f40;
            break;
        default:
            fl = 0;
            break;
        }
        if (q == 0 || (*q & 0x80000000) == 0) {
            func_0029C310(0x500);
        } else {
            func_0029C310(fl & 0x700);
        }
    }
}
