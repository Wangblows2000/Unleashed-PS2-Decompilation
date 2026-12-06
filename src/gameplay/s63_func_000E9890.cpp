#include "common.h"
struct S { char p[0x7F4]; char* f7f4; };
extern "C" {
void* func_000D6BD0(int);
char* func_000EA3B0(void*);
void* func_00222DC0(void*);
void func_000EA310(char*, void*);
void* func_000EA2A0(void*);
void func_000EA1E0(char*, void*);
void func_000EA170(char*, void*);
void func_000E9BA0(void*, char*);
void func_000E9C70(void*);
void* func_000E9C00(void*, char*);
void* func_000E9A80(void*, void*);
void* CsdDisp_Construct(void*, void*);
void func_000E9A10(void*, int);
void func_000E8710(void*, int);
void* func_000E77B0();
void func_001ED930(void*, void*);
void func_003AA990(void*, int);
void func_000E9890(S* s, int a1) {
    void* a = func_000D6BD0(0x14);
    if (a) a = func_000EA3B0(a);
    s->f7f4 = (char*)a;
    void* b = func_000D6BD0(0x10);
    if (b) b = func_00222DC0(b);
    func_000EA310(s->f7f4 + 8, b);
    void* c = func_000D6BD0(0x10);
    if (c) c = func_000EA2A0(c);
    func_000EA1E0(s->f7f4, c);
    func_000EA170(s->f7f4 + 0x10, 0);
    int f4 = 0, f3 = 0;
    char t0[0x18]; char t1[8];
    void* r = func_000D6BD0(0x54);
    if (r) {
        func_000E9BA0(t1, s->f7f4 + 8);
        f4 = 1;
        func_000E9C70(t0);
        f3 = f4;
        r = CsdDisp_Construct(r, func_000E9A80(func_000E9C00(t0, s->f7f4), t1));
    }
    if (f3) func_000E9A10(t0, -1);
    if (f4) func_000E8710(t1, -1);
    func_000EA170(s->f7f4 + 0x10, r);
    func_001ED930(func_000E77B0(), r);
    func_003AA990(r, a1);
}
}
