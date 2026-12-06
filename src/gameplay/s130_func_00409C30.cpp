#include "common.h"
class C_0084A2C0 { public: float x, y, z; virtual ~C_0084A2C0() {} };
class UnkVirt_00409C30 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void*); };
struct Row { int p; int pad[4]; };
struct Nd { char pad[0x14]; int a; int b; };
extern "C" {
extern Row D_007F6D80[];
extern int D_00872FA0; extern void* D_00872F58; extern float D_008711E0;
void* func_001F7D20(int);
Nd* func_000FDA10(void*, int);
void func_00108D70(void*, int, int);
UnkVirt_00409C30* func_001090D0(void*, int);
UnkVirt_00409C30* func_00109540(void*, int);
C_0084A2C0 func_00409570(int);
void* func_00552A30(void*, int, int);
void* hkpBoxShape_Construct(void*, void*, float);
void func_001091E0(void*, void*);
void* func_001FE690(void*);
void* func_001FE9D0(void*, int, int);
void* func_001FEE70(void*, void*);
void func_00409E40(void*);
void func_00409C30(char* t) {
    int idx = *(int*)(t + 0x19C);
    void* p = func_001F7D20(D_007F6D80[idx].p);
    Nd* y = func_000FDA10(func_000FDA10(p, 3), 0);
    int s = y->b;
    Nd* w = func_000FDA10(func_000FDA10(p, 3), 0);
    func_00108D70(t, w->a, s);
    func_001090D0(t, 0)->v3((void*)D_00872FA0);
    {
    C_0084A2C0 pos = func_00409570(*(int*)(t + 0x19C));
    char* m = (char*)func_00552A30(D_00872F58, 0x30, 0x26);
    *(short*)(m + 4) = 0x30;
    if (m) {
        struct V3 { float x, y, z; int w; } v;
        v.x = pos.x; v.y = pos.y; v.z = pos.z; v.w = 0;
        m = (char*)hkpBoxShape_Construct(m, &v, D_008711E0);
    }
    *(void**)(t + 0x20C) = m;
    func_001091E0(t, m);
    UnkVirt_00409C30* q = func_00109540(t, 0);
    char b0[16], b1[16];
    void* a = func_001FE690(b0);
    q->v3(func_001FEE70(a, func_001FE9D0(b1, 0x10, 0xF)));
    }
    func_00409E40(t);
}
}
