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
struct W15RsMachine {
    virtual void v0();
    virtual void v1();
    virtual void begin(void* owner);
};
extern "C" {
SP func_001620C0(void*, const CO_00988050_009890F0&, f32);
extern const char* const D_0098EB10[];
extern const char* const D_0098EB20[];
extern const char* const D_0098EB40[];
extern const char* const D_0098EB50[];
extern const char* const D_0098EB30[];
}
struct S { u8 pad[0xCC]; f32 uCC; u8 pD0[0x9E0 - 0xD0]; W15RsMachine sm; };
static inline void play(S* s, const char* n) {
    CO_00988050_009890F0 c(n);
    SP r = func_001620C0(&s->sm, c, 0.0f);
}
extern "C" void func_0098A980(S* self, u8 st) {
    switch (st) {
    case 0: play(self, D_0098EB10[0]); break;
    case 1: play(self, D_0098EB20[0]); break;
    case 2: play(self, D_0098EB40[0]); break;
    case 3: play(self, D_0098EB50[0]); break;
    case 4: play(self, D_0098EB30[0]); break;
    }
    if (st != 1) self->uCC = 2.0f;
}
