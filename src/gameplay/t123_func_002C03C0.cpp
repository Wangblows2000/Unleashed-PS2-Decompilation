#include "common.h"
class V1 { public: char pad[8]; virtual void v0(); virtual void v1(int); virtual void v2(); virtual void v3(); virtual int v4(int); };
class X { public: char pad[0x1C]; virtual ~X(); };
struct S { u8 b0; u8 b1; u8 b2; char pad[0x1A0 - 3]; V1* p1A0; V1* p1A4; V1* p1A8; X* p1AC; X* p1B0[2]; X* p1B8; };
struct G8 { int a, b; };
extern "C" G8 D_00872C0C;
extern "C" void* func_000E65B0(G8* g);
extern "C" void func_002C0660(void* p, int n);
extern "C" void* func_000D6BD0(unsigned n);
extern "C" void* func_000E5920();
extern "C" void* func_000E5540(void* p, int n);
extern "C" X* TObjBGM_Construct(void* p, void* a, s8 b, int c);
extern "C" X* TObjVOICE_Construct(void* p, void* a, int b);
extern "C" int func_000E4BD0(X* p);
static inline void del(X*& p) { if (p) { delete p; p = 0; } }
static inline void chk(X*& p) { if (p == 0 || func_000E4BD0(p) == 0) p = 0; }
extern "C" void func_002C03C0(S* self) {
    self->b1 = 0;
    self->b2 = 0;
    func_002C0660(func_000E65B0(&D_00872C0C), 0xD);
    self->p1A0->v1(0);
    self->p1A4->v1(1);
    self->p1A8->v1(2);
    X** pa = &self->p1AC;
    del(*pa);
    if (self->p1A0->v4(0)) {
        X* t = (X*)func_000D6BD0(0x1D8);
        if (t) t = TObjBGM_Construct(t, func_000E5540(func_000E5920(), 0), 0, 1);
        self->p1AC = t;
        if (t == 0 || func_000E4BD0(t) == 0) *pa = 0;
    }
    for (int i = 0; i < 2; i++) {
        X** pb = &self->p1B0[i];
        del(*pb);
        if (!self->p1A4->v4(i)) continue;
        X* t = (X*)func_000D6BD0(0x1D8);
        if (t) t = TObjBGM_Construct(t, func_000E5540(func_000E5920(), 0), i, 0);
        *pb = t;
        if (t == 0 || func_000E4BD0(t) == 0) *pb = 0;
    }
    X** pc = &self->p1B8;
    del(*pc);
    if (self->p1A8->v4(0)) {
        X* t = (X*)func_000D6BD0(0x34);
        if (t) t = TObjVOICE_Construct(t, func_000E5540(func_000E5920(), 0), 0);
        self->p1B8 = t;
        if (t == 0 || func_000E4BD0(t) == 0) *pc = 0;
    }
}
