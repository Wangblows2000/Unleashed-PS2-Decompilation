#include "common.h"
typedef char* va_list;
class R { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); int rc; };
struct V {
    int flags;
    union { f32 f; R* p; } u;
    V(R* p) : flags(0x8000010) { u.p = p; if (flags & 0x8000000) u.p->rc++; }
    ~V() { if (flags & 0x8000000) { if (--u.p->rc == 0) u.p->v1(); } }
};
struct T { char pad[0x40]; int flags; union { f32 f; R* p; } u; char pad2[0x38]; void* h; };
extern "C" {
s32 func_00681AF0(const char* s);
char* func_00149EE0(void* h, s32 n);
void func_00686148(char* buf, const char* fmt, va_list args);
R* func_0013EB80(void* h, char* s, s32 n);
void func_00135B70(T* self, const char* fmt, ...) {
    va_list args;
    args = (va_list)__builtin_next_arg(fmt) - ((__builtin_args_info(2) >= 8) ? 0 : (8 - __builtin_args_info(2)) * 8);
    func_00686148(func_00149EE0(self->h, func_00681AF0(fmt) + 0x64), fmt, args);
    R* s = func_0013EB80(self->h, func_00149EE0(self->h, -1), -1);
    f32 of;
    V tmp(s);
    of = self->u.f;
    int old = self->flags;
    f32 nf = tmp.u.f;
    self->u.f = nf;
    int nfl = tmp.flags;
    self->flags = nfl;
    if (nfl & 0x8000000) self->u.p->rc++;
    if (old & 0x8000000) { R* r = (R*)*(R**)&of; if (--r->rc == 0) r->v1(); }
}
}
