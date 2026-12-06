#include "common.h"
struct E20 { f32 f; char pad[16]; };
extern "C" {
extern E20 D_00767618[];
extern const s32 D_0087395C __attribute__((section(".sdata")));
extern f32 D_00872774;
extern f32 D_008708A0;
extern void* D_00872F58;
void* func_00552A30(void* h, u32 n, s32 tag);
void* func_001FE730(void* out, int a);
void* func_001FE9D0(void* out, int a, int b);
void* func_001FEE70(void* a, void* b);
void func_00108E40(void*, void*, f32, f32, f32);
void func_002152F0(void*, void*);
}
static inline void* heapNew(u32 n) {
    void* p = func_00552A30(D_00872F58, n, 0x26);
    ((u16*)p)[2] = n;
    return p;
}
class CC_hkpSphereShape {
public:
    char pad[0x20];
    CC_hkpSphereShape(f32 k);
    static void* operator new(u32 n) { return heapNew(n); }
};
class UV {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(void* f);
};
extern "C" UV* func_001090D0(void* a, int b);
struct Obj {
    char pad0[0xC0];
    char sC0[0xE0];
    s32 idx;
    char pad1A4[4];
    f32 f1A8;
    char pad1AC[0x44];
    CC_hkpSphereShape* shape;
};
extern "C" void func_004D3E30(Obj* o) {
    u32 a[4];
    u32 b[4];
    if (D_0087395C) D_00767618[o->idx].f = D_00872774;
    o->shape = new CC_hkpSphereShape(D_00767618[o->idx].f);
    void* f = func_001FEE70(func_001FE730(a, 6), func_001FE9D0(b, 0xB, 6));
    func_00108E40(o, o->shape, o->f1A8, 0.5f, D_008708A0);
    func_001090D0(o, 0)->v3(f);
    func_002152F0(func_001090D0(o, 0), o->sC0);
}
