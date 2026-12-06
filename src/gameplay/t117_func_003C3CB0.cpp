#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" u8 D_00877120[];
extern "C" u8 D_008910E0[];
extern "C" u8 D_008569B0[];
extern "C" u8 D_008569E0[];
extern "C" u8 D_00856A20[];
extern "C" s32 D_008734CC;
extern "C" void* D_008734C8;
extern "C" void* D_00872F58;
extern "C" f32 D_0087084C;
extern "C" f32 D_008711E0;
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*);
extern "C" void* func_000E5540(void*, s32);
extern "C" void Gimmick_Construct2(void*, void*, void*);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void* func_000D6BD0(u32);
extern "C" void TObject_Construct(void*, void*);
extern "C" void* func_00552A30(void*, u32, s32);

extern "C" void func_003C4010(void*);
extern "C" void func_003C40D0(void*);
extern "C" void func_001F80F0(void*, void*);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void*);
class C_008569B0 {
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
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_008910E0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
struct P { s32 w[12]; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
extern "C" void* hkpCylinderShape_Construct(void*, const V4&, const V4&, f32, f32);
struct S {
    char pad0[0x1C];
    void* vt1C;
    char pad20[0x48 - 0x20];
    void* vt48;
    char pad4C[0xC0 - 0x4C];
    char mC0[0x170 - 0xC0];
    P m170;
    char m1A0[0x20];
    char m1C0[4];
};
struct X {
    char pad0[0x1C];
    void* vt;
    void* m20;
};
inline void mk() {
    if (!D_008734C8) {
        X* x;
        if ((x = (X*)func_000D6BD0(0x24)) != 0) {
            TObject_Construct(x, func_000E5540(instB(), 3));
            x->vt = D_00856A20;
            x->m20 = 0;
            void* q = func_00552A30(D_00872F58, 0x60, 0x26);
            *(s16*)((char*)q + 4) = 0x60;
            if (q) {
                V4 b(0.0f, 0.0f, 1.0f, 0.0f);
                V4 a(0.0f, 0.0f, 0.0f, 0.0f);
                q = hkpCylinderShape_Construct(q, a, b, D_0087084C, D_008711E0);
            }
            x->m20 = q;
        }
        D_008734C8 = x;
    }
}
extern "C" S* GimEvilHandle_Construct(S* self, P* p) {
    Gimmick_Construct2(self, p, func_000E5540(instB(), 8));
    self->vt1C = D_008569B0;
    self->vt48 = D_008569E0;
    self->m170 = *p;
    NNModel_Construct(self->m1A0);
    NNTexList_Construct(self->m1C0);
    D_008734CC++;
    mk();
    func_003C4010(self);
    func_003C40D0(self);
    func_001F80F0(self, &func_001F9D00(self->mC0));
    ((C_008569B0*)self)->v19(2, 2000);
    return self;
}
/* GimEvilHandle_Construct was func_003C3CB0 (address 0x003C3CB0); evidence: analysis/naming/names.csv */
