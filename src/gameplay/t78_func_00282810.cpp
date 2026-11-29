#include "common.h"
class O_00282810 { public: virtual void v0(void* a); virtual void v1(void* a); };
class V_00282810 { public: virtual int v0(void* a); };
struct N1_00282810 { void* p0; N1_00282810* next; O_00282810* o; };
struct It1_00282810 {
    N1_00282810* p;
    It1_00282810(N1_00282810* x) : p(x) {}
    bool operator==(const It1_00282810& b) const { return p == b.p; }
    bool operator!=(const It1_00282810& b) const { return p != b.p; }
    N1_00282810* operator->() const { return p; }
    It1_00282810& operator++() { p = p->next; return *this; }
};
struct It2_00282810;
extern "C" void func_000FEA60(It2_00282810* it);
struct It2_00282810 {
    char* p;
    It2_00282810() {}
    It2_00282810(const It2_00282810& o) : p(o.p) {}
    It2_00282810 operator++(int) { It2_00282810 t(*this); func_000FEA60(this); return t; }
};
extern "C" V_00282810* func_002864C0(void* p);
extern "C" void func_002834D0(void* l, It2_00282810 it);
struct H_00282810 { void* p0; N1_00282810* next; };
struct S_00282810 {
    char pad[0x18]; H_00282810 h1; char l2[4]; char e2[8]; It2_00282810 b2;
};
typedef void (O_00282810::*PM_00282810)(void*);
extern "C" void func_00282810(S_00282810* self) {
    It2_00282810 j;
    PM_00282810 f = &O_00282810::v1;
    N1_00282810* e = (N1_00282810*)&self->h1;
    for (It1_00282810 i(self->h1.next); i != It1_00282810(e); ++i) (i->o->*f)(self);
    j = self->b2;
    while (j.p != self->e2) {
        if (!func_002864C0(j.p + 0x10)->v0(self)) func_002834D0(self->l2, j++);
        else func_000FEA60(&j);
    }
}
