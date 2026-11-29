#include "common.h"
struct P { char pad[0x14]; f32 v; };
struct O { char pad[0x74]; u32 flags; P* p; u32 f2; };
struct T { char pad[0xC]; O* o; };
extern "C" void* func_0028DEF0(int, const char*, int);
extern "C" void func_0028ED40(O*);
extern "C" char D_007CB2D0[];
extern "C" void func_00281E00(T* t, f32 v) {
    O* o = t->o;
    if ((o->flags & 0x20) && o->p->v == v) return;
    o->flags |= 0x20;
    if (!o->p) o->p = (P*)func_0028DEF0(0x3C, D_007CB2D0, 0x430);
    o->p->v = v;
    o->f2 &= ~0x20;
    o->f2 &= ~0x200000;
    o->f2 &= ~0x80000;
    func_0028ED40(o);
}
