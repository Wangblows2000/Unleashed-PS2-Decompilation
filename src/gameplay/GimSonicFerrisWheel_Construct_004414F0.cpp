#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" u8 D_00877120[];
extern "C" u8 D_00897AB0[];
extern "C" u8 D_00859450[];
extern "C" u8 D_00859480[];
extern "C" u8 D_00859510[];
extern "C" s32 D_008736CC;
extern "C" void* D_008736C8;
extern "C" void* D_00872F58;
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*);
extern "C" void* func_000E5540(void*, s32);
extern "C" void Gimmick_Construct2(void*, void*, void*);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void* func_000D6BD0(u32);
extern "C" void TObject_Construct(void*, void*);
extern "C" void* func_00552A30(void*, u32, s32);

extern "C" void func_004418D0(void*);
extern "C" void func_004419E0(void*);
extern "C" void func_00441AC0(void*);
extern "C" void NNMotion_Construct(void*);
extern "C" void* hkpSphereShape_Construct(void*, f32);
extern "C" void func_001F80F0(void*, void*);
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void*);
class GimSonicFerrisWheel {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(s32 a, s32 b);
};
inline void* instB() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_00897AB0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
struct P { s32 w[12]; };
struct S {
    char pad0[0x1C];
    void* vt1C;
    char pad20[0x48 - 0x20];
    void* vt48;
    char pad4C[0xC0 - 0x4C];
    char mC0[0x170 - 0xC0];
    u8 m170;
    P m174;
    char m1A4[0x20];
    char m1C4[0x18];
    char m1DC[0x28];
    u8 m204;
    u8 m205;
    s32 m208;
    s32 m20C;
    s32 m210;
};
struct X {
    char pad0[0x1C];
    void* vt;
    void* m20;
};
inline void mk() {
    if (!D_008736C8) {
        X* x;
        if ((x = (X*)func_000D6BD0(0x24)) != 0) {
            TObject_Construct(x, func_000E5540(instB(), 3));
            x->vt = D_00859510;
            x->m20 = 0;
            void* q = func_00552A30(D_00872F58, 0x20, 0x26);
            *(s16*)((char*)q + 4) = 0x20;
            if (q) q = hkpSphereShape_Construct(q, 0.5f);
            x->m20 = q;
        }
        D_008736C8 = x;
    }
}
extern "C" S* GimSonicFerrisWheel_Construct(S* self, P* p) {
    Gimmick_Construct2(self, p, func_000E5540(instB(), 8));
    self->vt1C = D_00859450;
    self->vt48 = D_00859480;
    self->m170 = 0;
    self->m174 = *p;
    NNModel_Construct(self->m1A4);
    NNTexList_Construct(self->m1C4);
    NNMotion_Construct(self->m1DC);
    self->m204 = 0;
    self->m205 = 0;
    self->m208 = 0;
    self->m20C = 0;
    self->m210 = 0;
    mk();
    D_008736CC++;
    func_004418D0(self);
    func_004419E0(self);
    func_00441AC0(self);
    func_001F80F0(self, &func_001F9D00(self->mC0));
    ((GimSonicFerrisWheel*)self)->v19(2, 2000);
    return self;
}
/* GimSonicFerrisWheel_Construct was func_004414F0 (address 0x004414F0); evidence: analysis/naming/names.csv */
