#include "common.h"
extern "C" char* D_00872CE8;
extern "C" char D_007EE2F8[];
extern "C" void func_000FE1A0(void*, void*);
extern "C" void* func_000FDA10(void*, int);
extern "C" void func_000FD0C0(void*, int);
extern "C" void CNutsTestScripName_Construct(void*, int);
extern "C" void CNutsTestScripName_Destruct(void*, int);
extern "C" void func_002A3540(void*, int);
extern "C" int func_0038D730(void*, void*);
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void* CScenarioPlay_Construct(void*, int, void*, int, int);
extern "C" void func_0038AED0(void*, void*, int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct S {
    char b[0x1C]; int n; char pd[0x10];
    S(void* p) { func_000FE1A0(this, p); }
    ~S() { func_000FD0C0(this, -1); }
    char* at(int i) { return (char*)func_000FDA10(this, i); }
};
struct W {
    char b[0x10]; int f; char pd[0x2C];
    W(int t) { CNutsTestScripName_Construct(this, t); }
    ~W() { CNutsTestScripName_Destruct(this, -1); }
};
struct Obj { char pad[0x240]; };
extern "C" void* func_00389E90(int t, void* v) {
    S a(D_00872CE8 + 0xCC);
    S b(a.at(9));
    S c(b.at(0));
    int n = c.n;
    W w(t);
    int found = t;
    int i = 0;
    goto test;
body:
    if (func_0038D730(*(void**)(c.at(i) + 8), D_007EE2F8)) {
        func_002A3540(&w, *(int*)(c.at(i) + 0x14));
        if (w.f) { found = i; goto done; }
    }
    i++;
test:
    if (i < n) goto body;
done:
    void* r = new Obj;
    if (r) r = CScenarioPlay_Construct(r, 4, &b, found, 0);
    if (r) func_0038AED0(r, v, 4);
    return r;
}
