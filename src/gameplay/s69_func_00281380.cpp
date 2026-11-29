#include "common.h"
struct O { char pad[0x74]; u32 flags; s32* p; u32 f2; };
struct T { char pad[0xC]; O* o; };
extern "C" void* func_0028DEF0(int, const char*, int);
extern "C" void func_0028ED40(O*);
extern "C" char D_007CB2D0[];
extern "C" void func_00281380(T* t, s32 v) {
    O* o = t->o;
    if ((o->flags & 1) && *o->p == v) return;
    o->flags |= 1;
    if (!o->p) o->p = (s32*)func_0028DEF0(0x3C, D_007CB2D0, 0x18F);
    *o->p = v;
    o->f2 &= ~1;
    o->f2 &= ~0x80000;
    func_0028ED40(o);
}
