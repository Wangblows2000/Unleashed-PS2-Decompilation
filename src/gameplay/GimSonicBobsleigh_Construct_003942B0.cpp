#include "common.h"
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern "C" void* D_00872F58;
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct CC_hkpBoxShape {
    u8 raw[0x30];
    CC_hkpBoxShape(f32 r, const V4& a);
    static void* operator new(unsigned int n) { void* p = func_00552A30(D_00872F58, n, 0x26); ((u16*)p)[2] = n; return p; }
};
struct CC_hkpSphereShape {
    u8 raw[0x20];
    CC_hkpSphereShape(f32 r);
    static void* operator new(unsigned int n) { void* p = func_00552A30(D_00872F58, n, 0x26); ((u16*)p)[2] = n; return p; }
};
extern "C" void func_001F9760(void*, const void*);
struct B68 { s32 w[17]; };
struct M { char p0[0x1C]; void* vt; CC_hkpBoxShape* a; CC_hkpSphereShape* b; };
class UnkVirt_003942B0 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();  virtual void v19(int, int); };
extern "C" {
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00890E28[];
extern u8 D_00855F60[];
extern u8 D_00855F90[];
extern u8 D_00855FF0[];
extern u8 D_0084A2C0[];
extern u8 D_007C2DD0[];
extern s32 D_0087341C;
extern M* D_00873418;
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_000E5540(void*, int);
void Gimmick_Construct2(void*, void*, s32);
void NNModel_Construct(void*);
void NNTexList_Construct(void*);
void CLCube_ConstructByKind(void*, int, int);
void* func_000D6BD0(unsigned int);
void TObject_Construct(void*, s32);
void func_00394700(void*);
void func_003947C0(void*);
void GimSonicBobsleigh_SendBobsleighTakeOn(void*);
}
static inline void* Mgr() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00890E28);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" char* GimSonicBobsleigh_Construct(char* s, B68* a) {
    Gimmick_Construct2(s, a, func_000E5540(Mgr(), 8));
    *(void**)(s + 0x1C) = D_00855F60;
    *(void**)(s + 0x48) = D_00855F90;
    *(u8*)(s + 0x170) = 0;
    *(B68*)(s + 0x174) = *a;
    NNModel_Construct(s + 0x1B8);
    NNTexList_Construct(s + 0x1D8);
    CLCube_ConstructByKind(s + 0x1F0, 0, 0);
    *(u8*)(s + 0x1F8) = 0;
    *(u8*)(s + 0x1F9) = 0;
    *(void**)(s + 0x20C) = D_0084A2C0;
    func_001F9760(s + 0x200, D_007C2DD0);
    D_0087341C++;
    if (!D_00873418) {
        M* m;
        if ((m = (M*)func_000D6BD0(0x28)) != 0) {
            TObject_Construct(m, func_000E5540(Mgr(), 3));
            m->vt = D_00855FF0;
            m->a = 0;
            m->b = 0;
            m->a = new CC_hkpBoxShape(0.05f, V4(0.5f, 0.02f, 0.5f, 0.0f));
            m->b = new CC_hkpSphereShape(1.0f);
        }
        D_00873418 = m;
    }
    func_00394700(s);
    func_003947C0(s);
    GimSonicBobsleigh_SendBobsleighTakeOn(s);
    ((UnkVirt_003942B0*)s)->v19(2, 0x7D0);
    return s;
}
/* GimSonicBobsleigh_Construct was func_003942B0 (address 0x003942B0); evidence: analysis/naming/names.csv */
