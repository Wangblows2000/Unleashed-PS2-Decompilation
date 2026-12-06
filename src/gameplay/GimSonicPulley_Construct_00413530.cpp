#include "common.h"
extern "C" {
void TMainTask_Construct(void* p);
void TMainTask_Destruct();
void func_00539F80(void* p, void* a, void* b);
void* func_000E5540(void* p, int n);
void* func_00552A30(void* pool, unsigned int n, int tag);
void func_00413A20(void* p);
void func_00413AD0(void* p);
void func_00413B60(void* p);
}
void* operator new(unsigned int n);
extern u8 D_00877120[]; extern u8 D_00892100[];
extern void* D_00872CD8; extern s8 D_00872C48;
extern void* D_00872F58;
static inline void* get1() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00892100);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void* p);
extern "C" void func_001F80F0(void* p, const CVector& v);
class CC_hkpSphereShape {
public:
    char pad[0x20];
    CC_hkpSphereShape(f32 f);
    static void* operator new(unsigned int n) {
        void* m = func_00552A30(D_00872F58, n, 0x26);
        *(u16*)((char*)m + 4) = n;
        return m;
    }
};
class CC_TObject { public: char pad0[4]; u16 f4; char pad[0x16]; virtual void v0(); CC_TObject(void* r); };
class StaticGimSonicPulley : public CC_TObject {
public:
    CC_hkpSphereShape* f20;
    virtual void v0();
    StaticGimSonicPulley() : CC_TObject(func_000E5540(get1(), 3)), f20(0) { f20 = new CC_hkpSphereShape(0.5f); }
};
extern StaticGimSonicPulley* D_00873600;
extern s32 D_00873604;
struct S60 { s32 w[15]; };
class B1 { public: char pad[0x1C]; virtual void u0(); virtual void k1(); virtual void k2(); virtual void k3(); virtual void k4(); virtual void k5(); virtual void k6(); virtual void k7(); virtual void k8(); virtual void k9(); };
class B2 { public: char pad[0x28]; virtual void w0(); virtual void w1(); virtual void w2(); virtual void w3(); virtual void w4(); virtual void w5(); virtual void w6(); };
class CC_Gimmick_2 : public B1, public B2 { public: char f4C[0x124]; CC_Gimmick_2(const S60* p, void* r); };
class CC_NNModel { public: char pad[0x20]; CC_NNModel(); };
class CC_NNTexList { public: char pad[0x18]; CC_NNTexList(); };
class CC_00322180 { public: char pad[0x90]; CC_00322180(); };
class GimSonicPulley : public CC_Gimmick_2 {
public:
    u8 f170;
    S60 m174;
    CC_NNModel m1B0;
    CC_NNTexList m1D0;
    char f1E8[8];
    CC_00322180 m1F0;
    u8 f280;
    u8 f281;
    s32 f284;
    s32 f288;
    s32 f28C;
    s32 f290;
    s32 f294;
    s32 f298;
    virtual void u0();
    virtual void nv(int a, int b);
    GimSonicPulley(const S60* p);
};
GimSonicPulley::GimSonicPulley(const S60* p) : CC_Gimmick_2(p, func_000E5540(get1(), 8)), f170(0), m174(*p),
    f280(0), f281(0), f284(0), f288(0), f28C(0), f290(0), f294(-1), f298(-1) {
    if (!D_00873600) D_00873600 = new StaticGimSonicPulley;
    D_00873604++;
    func_00413A20(this);
    func_00413AD0(this);
    func_00413B60(this);
    func_001F80F0(this, func_001F9D00((char*)this + 0xC0));
    nv(2, 0x7D0);
}
/* GimSonicPulley_Construct was func_00413530 (address 0x00413530); evidence: analysis/naming/names.csv */
