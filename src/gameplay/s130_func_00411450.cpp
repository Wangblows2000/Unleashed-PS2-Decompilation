#include "common.h"
class UnkVirt_00411450 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void*); };
struct Nd { char pad[0x14]; int a; int b; };
extern "C" {
extern int D_00872FA0;
int func_00412600(void*);
void* func_001F7D20(int);
Nd* func_000FDA10(void*, int);
void func_00108D70(void*, int, int);
UnkVirt_00411450* func_001090D0(void*, int);
void func_002152F0(void*, void*);
void* func_001FE7A0(void*, int, int);
void* func_001FE6E0(void*);
void* func_001FEE70(void*, void*);
void func_00411450(char* t) {
    void* p = func_001F7D20(func_00412600(t));
    int s = func_000FDA10(func_000FDA10(p, 3), 0)->b;
    func_00108D70(t, func_000FDA10(func_000FDA10(p, 3), 0)->a, s);
    s = func_000FDA10(func_000FDA10(p, 3), 1)->b;
    func_00108D70(t, func_000FDA10(func_000FDA10(p, 3), 1)->a, s);
    func_001090D0(t, 0)->v3((void*)D_00872FA0);
    func_002152F0(func_001090D0(t, 0), t + 0xC0);
    UnkVirt_00411450* q = func_001090D0(t, 1);
    char b0[16], b1[16];
    void* a = func_001FE7A0(b0, 0x34, 0xB);
    q->v3(func_001FEE70(a, func_001FE6E0(b1)));
    func_002152F0(func_001090D0(t, 1), t + 0xC0);
}
}
