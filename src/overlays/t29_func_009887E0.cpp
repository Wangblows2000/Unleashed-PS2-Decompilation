#include "common.h"
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; SP(const SP&); };
struct CO_0098D2F0_0098F3A0 {
    char pad[0xC];
    CO_0098D2F0_0098F3A0(const char* s);
    ~CO_0098D2F0_0098F3A0();
};
struct O { u8 p0[0x9DC]; u8 u9DC[0xD94 - 0x9DC]; s32 uD94; s32 uD98; };
struct T { u8 p0[0x5C]; O* o; };
extern "C" char D_00997948[];
extern "C" char D_00997950[];
extern "C" SP func_001620C0(void*, const CO_0098D2F0_0098F3A0&, f32);
extern "C" void func_009887E0(T* t) {
    switch (t->o->uD98) {
    case 0: {
        CO_0098D2F0_0098F3A0 c(D_00997948);
        SP r = func_001620C0(t->o->u9DC, c, 0.0f);
    }
        t->o->uD94 = 30;
        t->o->uD98 = 1;
        break;
    case 1: {
        CO_0098D2F0_0098F3A0 c(D_00997950);
        SP r = func_001620C0(t->o->u9DC, c, 0.0f);
    }
        t->o->uD94 = 30;
        t->o->uD98 = 0;
        break;
    }
}
