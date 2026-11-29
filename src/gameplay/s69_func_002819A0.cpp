#include "common.h"
struct P { char pad[0x20]; s32 arr[1]; };
struct O { char pad[0x48]; s32 arr48[1]; char pad2[0x74 - 0x4C]; u32 flags; P* p; u32 f2; };
struct T { char pad[0xC]; O* o; };
extern "C" void* func_0028DEF0(int, const char*, int);
extern "C" void func_0028A7D0(O*);
extern "C" void func_0028A8B0(O*);
extern "C" char D_007CB2D0[];
extern "C" void func_002819A0(T* t, int i, s32* v) {
    O* o = t->o;
    u32 m = 0x100 << i;
    if ((o->flags & m) && *v == o->p->arr[i]) return;
    o->flags |= m;
    if (!o->p) o->p = (P*)func_0028DEF0(0x3C, D_007CB2D0, 0x335);
    o->p->arr[i] = *v;
    o->arr48[i] = *v;
    func_0028A7D0(t->o);
    func_0028A8B0(t->o);
    o->f2 |= m;
}
