#include "common.h"
class O38 { public: virtual void v0(); virtual void v1(); int rc; };
struct H38 {
    u32 flags; O38* p;
    H38() : flags(0x01000001), p(0) {}
    ~H38() { if (flags & 0x08000000) { if (--p->rc == 0) p->v1(); } }
};
struct S38 { char pad[0x30]; int n30; char pad2[0x4]; H38 h38; u32 n40; char pad3[4]; u32 f48; };
extern "C" void func_001576B0(void* a, void* b);
extern "C" void func_00157010(void* a, void* b, int c, int d, void* e, int f);
extern "C" void func_001575E0(void* a, int b);
extern "C" void func_00154E50(S38* s, void* v) {
    if (s->f48 != 0x01000001) {
        H38 tmp;
        func_001576B0(s, &s->h38);
        func_001576B0(s, v);
        func_00157010(s, &s->f48, 2, s->n30 - 2, &tmp, 0);
        func_001575E0(s, 2);
    }
}
