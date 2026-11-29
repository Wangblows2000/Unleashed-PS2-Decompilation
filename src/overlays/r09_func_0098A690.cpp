#include "common.h"
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) {}
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; };
struct CO_00988050_009890F0 {
    char pad[0xC];
    CO_00988050_009890F0(const char* s);
    ~CO_00988050_009890F0();
};
union W15RsAny { void* obj_ptr; void (*func_ptr)(); };
typedef void (*W15RsManager)(W15RsAny& in, W15RsAny& out, s32 op);
struct W15RsVtable { W15RsManager manager; void* invoker; };
struct W15RsFunction {
    W15RsVtable* vtable;
    W15RsAny functor;
    u8 unk8[0x10];
    ~W15RsFunction() {
        if (vtable) {
            if (vtable->manager) vtable->manager(functor, functor, 1);
            vtable = 0;
        }
    }
};
struct W15RsMachine {
    virtual void v0();
    virtual void v1();
    virtual void begin(void* owner);
};
extern "C" {
void func_00163B50(W15RsMachine* m);
void func_00161CB0(W15RsMachine* m, const CO_00988050_009890F0& name, const W15RsFunction& f);
SP func_001620C0(void*, const CO_00988050_009890F0&, f32);
extern const char* const D_0098EB10[]; W15RsFunction func_0098C440();
extern const char* const D_0098EB20[]; W15RsFunction func_0098C5C0();
extern const char* const D_0098EB40[]; W15RsFunction func_0098C740();
extern const char* const D_0098EB50[]; W15RsFunction func_0098C8C0();
extern const char* const D_0098EB30[]; W15RsFunction func_0098CA40();
}
struct S { u8 pad[0xCC]; f32 uCC; u8 pD0[0x9E0 - 0xD0]; W15RsMachine sm; };
static inline void play(S* s, const char* n) {
    CO_00988050_009890F0 c(n);
    func_001620C0(&s->sm, c, 0.0f);
}
extern "C" void func_0098A690(S* self) {
    self->sm.begin(self);
    const char* n = D_0098EB10[0];
    { CO_00988050_009890F0 a(n); func_00161CB0(&self->sm, a, func_0098C440()); }
    { CO_00988050_009890F0 a(D_0098EB20[0]); func_00161CB0(&self->sm, a, func_0098C5C0()); }
    { CO_00988050_009890F0 a(D_0098EB40[0]); func_00161CB0(&self->sm, a, func_0098C740()); }
    { CO_00988050_009890F0 a(D_0098EB50[0]); func_00161CB0(&self->sm, a, func_0098C8C0()); }
    { CO_00988050_009890F0 a(D_0098EB30[0]); func_00161CB0(&self->sm, a, func_0098CA40()); }
    func_00163B50(&self->sm);
    {
        CO_00988050_009890F0 c(n);
        SP r = func_001620C0(&self->sm, c, 0.0f);
    }
    self->uCC = 2.0f;
}
