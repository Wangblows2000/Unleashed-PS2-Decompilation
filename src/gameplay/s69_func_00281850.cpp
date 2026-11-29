#include "common.h"
struct P { char pad[0x18]; f32 v; };
struct O { char pad[0x40]; f32 f40; char pad2[0x30]; u32 flags; P* p; u32 f2; };
struct Q { char pad[0xC]; int w; char pad2[0x30]; Q* q40; };
struct T { char pad[0xC]; O* o; Q* q; };
extern "C" void* func_0028DEF0(int, const char*, int);
extern "C" void func_0028ED40(O*);
extern "C" void func_0028ACE0(O*, int, int);
extern "C" char D_007CB2D0[];
extern "C" void func_00281850(T* t, f32 v) {
    O* o = t->o;
    if ((o->flags & 0x40) && o->p->v == v) return;
    o->flags |= 0x40;
    if (!o->p) o->p = (P*)func_0028DEF0(0x3C, D_007CB2D0, 0x2E4);
    o->p->v = v;
    o->f40 = v;
    Q* q = t->q;
    if (q->q40) func_0028ACE0(t->o, q->w, q->q40->w);
    o->f2 &= ~0x40;
    o->f2 &= ~0x80000;
    func_0028ED40(o);
}
