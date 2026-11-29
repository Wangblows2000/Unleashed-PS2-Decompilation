#include "common.h"
struct E { char pad[8]; u8 f8; char pad2[0x28 - 9]; f32 f34; char pad3[0x48 - 0x28 - 4]; s32 f48; char pad4[4]; };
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
    char pad[0xB8]; u32 n; A a;
    It end() { It r(a.data() + n); return r; }
    It begin() { return It(a.begin()); }
};
extern "C" void func_003440B0(S* s, s32 id, f32 v) {
    It it = s->begin();
    while (it != s->end()) {
        if (id == it->f48) {
            it->f34 = v;
            it->f8 = 1;
            it++;
        } else {
            it++;
        }
    }
}
