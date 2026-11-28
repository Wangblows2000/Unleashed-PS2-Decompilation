#include "common.h"
class UnkVirt_0011AC80 { public: virtual void v0(); virtual void v1(); s32 cnt; };
union U { f32 f; UnkVirt_0011AC80* p; };
struct R { u32 flags; U u; };
struct T { char pad[0x40]; R r; };
extern R D_00872DC0;
extern "C" void func_0011AC80(T* t) {
    U old = t->r.u;
    u32 f = t->r.flags;
    t->r.u = D_00872DC0.u;
    u32 bf = D_00872DC0.flags;
    t->r.flags = bf;
    if (bf & 0x08000000) t->r.u.p->cnt++;
    if (f & 0x08000000) {
        if (--old.p->cnt == 0) old.p->v1();
    }
}
