#include "common.h"
struct E { s32 f0; s32 f4; s32 f8; char pad[8]; };
struct CIt { E* p; CIt() {} };
struct It {
    E* p;
    It(E* q) : p(q) {}
    It(const CIt& o) : p(o.p) {}
    E* get() const { return p; }
    bool operator==(const It& o) const { return get() == o.get(); }
    bool operator!=(const It& o) const { return !(*this == o); }
    It operator++(int) { It t = *this; p++; return t; }
    E* operator->() const { return p; }
};
struct A {
    E* d;
    E*& data() { return d; }
    CIt begin() { CIt r; r.p = data(); return r; }
};
struct S {
    char pad[0xAC]; u32 n; A a;
    It end() { It r(a.data() + n); return r; }
    It begin() { return It(a.begin()); }
};
extern "C" void func_00343CA0(S* s, s32 v, f32 x, f32 y);
extern "C" void func_00346050(S* s, s32 a, s32 b, f32 x, f32 y) {
    It it = s->begin();
    while (it != s->end()) {
        if (a == it->f0 && b == it->f4) {
            func_00343CA0(s, it->f8, x, y);
        }
        it++;
    }
}
