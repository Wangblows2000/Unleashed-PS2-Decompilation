#include "common.h"
struct E { char pad[0x14]; s32 n14; s32 n18; };
extern "C" void func_000FD0C0(void* p, s32 f);
struct YY { char pad[0x14]; s32 n64; char p18[4]; s32 n6C; char p1C[0x38 - 0x20]; YY(const YY& o); ~YY() { func_000FD0C0(this, -1); } };
class UnkVirt_0037CDA0 { public: virtual void v0(); virtual void v1(); virtual void v2(s32 a); };
extern "C" char D_007ECE00[], D_007ECE08[], D_007ECE10[], D_007ECE18[];
struct S { char pad[0x4B0]; char o4B0[0x594 - 0x4B0]; void* p594; void* p598; char p59C[4]; UnkVirt_0037CDA0 o5A0; char p5A4[0x9F8 - 0x5A4]; s32 n9F8; };
extern "C" void* func_001F7C90(s32 a, s32 b);
extern "C" E* func_000FDA10(void* p, s32 k);
extern "C" void func_000DA560(void* a, void* b, E* c, const char* d);
extern "C" YY func_000FE1A0(E* e);
extern "C" void func_0039C850(void* o, s32 a, s32 b, s32 c);
extern "C" void func_0039C910(void* o, s32 i, s32 a, s32 b);
extern "C" void func_0028FBF0(void* p, s32 a);
extern "C" void func_0028FEC0(void* p, const char* s);
extern "C" void func_0028FF10(void* p, const char* s);
extern "C" void func_0028FAF0(void* p, s32 a);
extern "C" void func_0039C140(void* p, s32 a);
extern "C" void func_0037CDA0(S* s) {
    void* x = func_001F7C90(1, 0x1D);
    const char* tbl[2] = { D_007ECE00, D_007ECE08 };
    s->o5A0.v2(func_000FDA10(func_000FDA10(x, 0), 0)->n14);
    func_000DA560(s->o4B0, &s->o5A0, func_000FDA10(x, 1), tbl[s->n9F8 & 1]);
    YY y = func_000FE1A0(func_000FDA10(x, 2));
    func_0039C850(&s->o5A0, y.n6C, y.n64, 0);
    for (s32 i = 0; i < y.n6C; i++) {
        s32 b = func_000FDA10(&y, i)->n18;
        func_0039C910(&s->o5A0, i, func_000FDA10(&y, i)->n14, b);
    }
    s->p594 = &s->o5A0;
    s->p598 = &s->o5A0;
    func_0028FBF0((char*)s->p594 + 0x20, func_000FDA10(func_000FDA10(x, 0), 0)->n14);
    func_0028FEC0((char*)s->p594 + 0x20, D_007ECE10);
    func_0028FF10((char*)s->p594 + 0x20, D_007ECE18);
    func_0028FAF0((char*)s->p594 + 0x20, 1);
    func_0039C140(s->p594, 0);
}
