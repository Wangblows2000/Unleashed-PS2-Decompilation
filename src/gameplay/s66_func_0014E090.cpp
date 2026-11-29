#include "common.h"
class R { public: virtual void v0(); virtual void v1(); int rc; };
struct Obj { char pad[0x18]; int f18; };
struct In { int flags; Obj* o; };
struct Var {
    int flags;
    union { f32 f; R* p; } u;
    ~Var() { if (flags & 0x8000000) { if (--u.p->rc == 0) u.p->v1(); } }
};
extern "C" void func_001576B0();
extern "C" s32 func_001572A0(void*, void*, int, int, Var*);
extern "C" char* func_0014DF20(int);
extern "C" R* func_0013EB80(void*, char*, int);
extern "C" void func_0014E090(char* self, In* in, Var* out) {
    if (in->flags & 0x2000000) {
        if (in->o->f18 != 0) {
            func_001576B0();
            if (func_001572A0(self, in->o, 8, 1, out)) return;
        }
    }
    char* s = func_0014DF20(in->flags);
    R* t = func_0013EB80(*(void**)(self + 0x80), s, -1);
    Var tmp;
    tmp.flags = 0x8000010;
    tmp.u.p = t;
    if (tmp.flags & 0x8000000) tmp.u.p->rc++;
    f32 of = out->u.f;
    int ofl = out->flags;
    out->u.f = tmp.u.f;
    out->flags = tmp.flags;
    if (tmp.flags & 0x8000000) out->u.p->rc++;
    if (ofl & 0x8000000) { R* r = (R*)*(R**)&of; if (--r->rc == 0) r->v1(); }
}
