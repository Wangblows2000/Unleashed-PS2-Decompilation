#include "common.h"
class O { public: virtual void v0(); virtual void v1(); int rc; };
union U { f32 f; O* p; };
struct H {
    u32 flags; O* p;
    H() : flags(0x01000001), p(0) {}
    ~H() { if (flags & 0x08000000) { if (--p->rc == 0) p->v1(); } }
};
struct Val {
    u32 flags; U u;
    void set(const Val& o) {
        u32 of = flags;
        U ou = u;
        u = o.u;
        flags = o.flags;
        if (flags & 0x08000000) u.p->rc++;
        if (of & 0x08000000) { if (--ou.p->rc == 0) ou.p->v1(); }
    }
};
struct E { char pad[8]; Val v; };
struct Hd { unsigned idx : 24; unsigned hi : 8; };
struct S { char pad[0x18]; void* p18; char pad2[4]; E* a20; char pad3[8]; E* a2C; };
extern "C" s32 func_0014B650(void* a, void* b, H* c);
extern "C" s32 func_00122A70(S* s, void* k, Val* v) {
    H loc;
    if (func_0014B650(s->p18, k, &loc)) {
        if ((u32)loc.p & 0x2000000) {
            s->a20[((Hd&)loc.p).idx].v.set(*v);
        } else {
            s->a2C[((Hd&)loc.p).idx].v.set(*v);
        }
        return 1;
    }
    return 0;
}
