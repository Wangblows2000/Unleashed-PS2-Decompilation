#include "common.h"
extern "C" char* D_00872CE8;
extern "C" void func_000FE1A0(void*, void*);
extern "C" void* func_000FDA10(void*, int);
extern "C" void func_000FD0C0(void*, int);
extern "C" void CNutsTestScripName_Construct(void*, void*);
extern "C" void CNutsTestScripName_Destruct(void*, int);
extern "C" void func_002A3540(void*, int);
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void* CScenarioPlay_Construct(void*, int, void*, int, void*);
extern "C" void func_0038AED0(void*, void*, int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct S {
    char b[0x1C]; int n; char pd[0x10];
    S(void* p) { func_000FE1A0(this, p); }
    ~S() { func_000FD0C0(this, -1); }
    void* at(int i) { return func_000FDA10(this, i); }
};
struct W {
    char b[0x10]; int f; char pd[0x2C];
    W(void* t) { CNutsTestScripName_Construct(this, t); }
    ~W() { CNutsTestScripName_Destruct(this, -1); }
};
struct Obj { char pad[0x240]; };
extern "C" void* func_0038A000(void* t, void* v) {
    S a(D_00872CE8 + 0xCC);
    S b(a.at(9));
    int found = -1;
    S c(b.at(0));
    int n = c.n;
    W w(t);
    int i = 2;
    goto test;
body:
    func_002A3540(&w, *(int*)((char*)c.at(i) + 0x14));
    if (w.f) { found = i; goto done; }
    i++;
test:
    if (i < n) goto body;
done:
    void* r = new Obj;
    if (r) r = CScenarioPlay_Construct(r, 5, &b, found, t);
    if (r) func_0038AED0(r, v, 4);
    return r;
}
