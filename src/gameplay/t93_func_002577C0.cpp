#include "common.h"
class UnkVirt_002577C0 { public: char pad[0x1C]; virtual ~UnkVirt_002577C0(); };
typedef UnkVirt_002577C0 T;
struct It {
    T** p;
    It(T** q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(*this == o); }
    It& operator++() { ++p; return *this; }
    T*& operator*() const { return *p; }
};
struct S {
    int f0;
    int n;
    T** data;
    char mC[0x10];
    char m1C[4];
    It begin() { return It(data); }
    It end() { return It(data + n); }
};
extern "C" void func_00259F80(void* p);
extern "C" void func_002395E0(void* p);
extern "C" void func_00257530(S* s);
extern "C" int func_00257920(S* s, int a, const char* n);
extern "C" void func_00239650(void* p, int v);
extern "C" void func_00239660(void* p, int v);
extern "C" void func_002579B0(S* s, int a, int r, int b, int c);
extern "C" char D_007C9EA0[];
extern "C" char D_007C9EA8[];
extern "C" char D_007C9EB8[];
extern "C" void func_002577C0(S* s, int a1, int a2, int a3, int a4) {
    It e = s->end();
    for (It it = s->begin(); it != e; ++it) delete *it;
    s->n = 0;
    func_00259F80(s->mC);
    func_002395E0(s->m1C);
    func_00257530(s);
    int r0 = func_00257920(s, a2, D_007C9EA0);
    int r1 = func_00257920(s, a2, D_007C9EA8);
    int r2 = func_00257920(s, a2, D_007C9EB8);
    func_00239650(s->m1C, r1);
    func_00239660(s->m1C, r2);
    if (r0) func_002579B0(s, a1, r0, a3, a4);
}
