#include "common.h"
class UnkVirt_0011A890 { public: virtual void v0(); virtual void v1(); s32 cnt; };
union U { f32 f; UnkVirt_0011A890* p; };
struct R { u32 flags; U u; };
extern "C" R* func_0011A890(R* a, R* b) {
    U old = a->u;
    u32 f = a->flags;
    a->u = b->u;
    u32 bf = b->flags;
    a->flags = bf;
    if (bf & 0x08000000) a->u.p->cnt++;
    if (f & 0x08000000) {
        if (--old.p->cnt == 0) old.p->v1();
    }
    return a;
}
