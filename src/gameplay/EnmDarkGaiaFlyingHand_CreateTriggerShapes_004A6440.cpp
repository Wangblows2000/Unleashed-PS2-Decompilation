#include "common.h"
extern "C" void* D_00872F58;
extern "C" char* D_00801F58[];
extern "C" char* const D_00801F80[];
extern "C" void* func_00552A30(void* h, u32 n, s32 tag);
extern "C" void* hkpSphereShape_Construct(void* p, f32 k);
extern "C" void* hkpBoxShape_Construct(void* p, f32 k, void* v);
extern "C" void func_0023AD20(void* self);
extern "C" void func_000DCC90(void* s, char* name);
extern "C" void func_000D2760(void* s, s32 n);
extern "C" void* func_001FE690(void* r);
extern "C" void* func_001FE9D0(void* r, s32 a, s32 b);
extern "C" void* Bitset128_ConstructWithBit(void* r, s32 a);
extern "C" void* func_001FEE70(void* a, void* b);
extern "C" void* func_0023AD70(void* self, void* s, void* o, void* f, void* x);
extern "C" void func_0023B0A0(void* self, s32 n);
static inline void* heapNew(u32 n) {
    void* p = func_00552A30(D_00872F58, n, 0x26);
    ((u16*)p)[2] = n;
    return p;
}
class UnkVirt_004A6440 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct V4 { f32 x, y, z; s32 w; void set(f32 a, f32 b, f32 c) { x = a; y = b; z = c; w = 0; } };
class CC_hkpSphereShape {
public:
    char pad[0x20];
    CC_hkpSphereShape(f32 k);
    static void* operator new(u32 n) { return heapNew(n); }
};
class CC_hkpBoxShape {
public:
    char pad[0x30];
    CC_hkpBoxShape(f32 k, const V4& v);
    static void* operator new(u32 n) { return heapNew(n); }
};
extern "C" void EnmDarkGaiaFlyingHand_CreateTriggerShapes(UnkVirt_004A6440* self) {
    char* s = (char*)self;
    if (*(void**)(s + 0xA88) == 0) {
        u32 s1[4];
        u32 s2[4];
        V4 v;
        u32 a1[4];
        u32 b1[4];
        u32 a2[4];
        u32 b2[4];
        *(void**)(s + 0xA88) = new CC_hkpSphereShape(*(f32*)(s + 0xA04));
        func_0023AD20(self);
        func_000DCC90(s1, D_00801F58[0]);
        void* f = func_001FEE70(func_001FE690(a1), func_001FE9D0(b1, 0xB, 0x10));
        *(void**)(s + 0xA80) = func_0023AD70(self, s1, *(void**)(s + 0xA88), f, self->v24());
        func_000D2760(s1, -1);
        func_0023B0A0(self, 1);
        v.set(*(f32*)(s + 0x9F0), *(f32*)(s + 0x9F4), *(f32*)(s + 0x9F8));
        *(void**)(s + 0xA8C) = new CC_hkpBoxShape(0.05f, v);
        func_000DCC90(s2, D_00801F80[0]);
        f = func_001FEE70(func_001FE690(a2), Bitset128_ConstructWithBit(b2, 0x10));
        *(void**)(s + 0xA84) = func_0023AD70(self, s2, *(void**)(s + 0xA8C), f, s + 0xAB0);
        func_000D2760(s2, -1);
    }
}
/* EnmDarkGaiaFlyingHand_CreateTriggerShapes was func_004A6440 (address 0x004A6440); evidence: analysis/naming/names.csv */
