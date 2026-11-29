#include "common.h"
class Obj { public: virtual void v0(); virtual void v1(); int ref; };
struct BF { unsigned idx : 24; unsigned b : 1; unsigned r : 7; };
union U { f32 f; Obj* p; int i; BF h; };
struct Val {
    u32 type; U u;
    Val(int v) { u.i = v; type = 0x01000001; }
    ~Val() { if (type & 0x08000000) { if (--u.p->ref == 0) u.p->v1(); } }
    Val& operator=(const Val& o) {
        u32 t = type;
        U old = u;
        u = o.u;
        type = o.type;
        if (type & 0x08000000) u.p->ref++;
        if (t & 0x08000000) { if (--old.p->ref == 0) old.p->v1(); }
        return *this;
    }
};
struct Ent { Val v; char pad[8]; };
struct S { char p0[0x18]; void* p18; char p1C[4]; Ent* t20; char p24[8]; Ent* t2C; };
extern "C" int func_0014BD40(void*, int, void*, void*, Val*);
extern "C" int func_00122880(S* self, void* a, void* b, Val* out) {
    Val v(0);
    int idx = func_0014BD40(self->p18, 0, a, b, &v);
    if (idx != -1) {
        u32 h = v.u.i;
        if (h & 0x01000000) {
            *out = self->t2C[h & 0xFFFFFF].v;
        } else {
            Val* e = &self->t20[h & 0xFFFFFF].v;
            Val* src = (e->type != 0x08010000) ? e : (Val*)((char*)e->u.p + 0xC);
            *out = *src;
        }
    }
    return idx;
}
