#include "common.h"
class RC { public: virtual void v0(); virtual void v1(); s32 rc; };
struct Str { void* vt; s32 rc; char pad8[0xC]; s32 len; char pad18[4]; char s[1]; };
struct Var {
    u32 flags; Str* p;
    ~Var() { if (flags & 0x8000000) { if (--p->rc == 0) ((RC*)p)->v1(); } }
};
struct VM { char pad[0x80]; void* f80; };
extern "C" {
extern char D_007AB078[];
s32 func_0011CBE0(VM*, s32*, s32*, Var*);
s32 func_0011AB80(VM*, char*);
Str* func_0013EB80(void*, char*, s32);
void func_001576B0(VM*, Var*);
}
extern "C" s32 func_0011F300(VM* v) {
    s32 a;
    s32 b;
    Var o;
    o.flags = 0x1000001;
    o.p = 0;
    if (func_0011CBE0(v, &a, &b, &o) < 0) return -1;
    if (a < 0) a += o.p->len;
    if (b < 0) b += o.p->len;
    if (b < a) return func_0011AB80(v, D_007AB078);
    Var t;
    t.p = func_0013EB80(v->f80, o.p->s + a, b - a);
    t.flags = 0x8000010;
    if (t.flags & 0x8000000) t.p->rc++;
    func_001576B0(v, &t);
    return 1;
}
