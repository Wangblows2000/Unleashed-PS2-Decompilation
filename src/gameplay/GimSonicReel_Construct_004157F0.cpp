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
extern u8 D_00877120[]; extern u8 D_00892140[];
extern void* D_00872CD8; extern s8 D_00872C48;
extern void* D_00872F58;
static inline void* get1() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00892140);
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
class StaticGimSonicReel : public CC_TObject {
public:
    CC_hkpSphereShape* f20;
    virtual void v0();
    StaticGimSonicReel() : CC_TObject(func_000E5540(get1(), 3)), f20(0) { f20 = new CC_hkpSphereShape(0.5f); }
};
extern StaticGimSonicReel* D_00873610;
extern s32 D_00873614;
struct S60 { s32 w[12]; f32 f30; f32 f34; s32 w38; };
class B1 { public: char pad[0x1C]; virtual void u0(); virtual void k1(); virtual void k2(); virtual void k3(); virtual void k4(); virtual void k5(); virtual void k6(); virtual void k7(); virtual void k8(); virtual void k9(); };
class B2 { public: char pad[0x28]; virtual void w0(); virtual void w1(); virtual void w2(); virtual void w3(); virtual void w4(); virtual void w5(); virtual void w6(); };
class CC_Gimmick_2 : public B1, public B2 { public: char f4C[0x124]; CC_Gimmick_2(const S60* p, void* r); };
extern "C" void __construct_array(void* p, void* c, void* d, int n, int k);
extern "C" void NNModel_Construct();
extern "C" void NNModel_Destruct();
extern "C" void NNTexList_Construct();
extern "C" void NNTexList_Destruct();
class GimSonicReel : public CC_Gimmick_2 {
public:
    u8 f170;
    S60 m174;
    char m1B0[0x40];
    char m1F0[0x30];
    u8 f220;
    u8 f221;
    f32 f224;
    s32 f228;
    s32 f22C;
    s32 f230;
    s32 f234;
    virtual void u0();
    GimSonicReel(const S60* p);
};
GimSonicReel::GimSonicReel(const S60* p) : CC_Gimmick_2(p, func_000E5540(get1(), 8)), f170(0), m174(*p) {
    __construct_array(m1B0, (void*)NNModel_Construct, (void*)NNModel_Destruct, 0x20, 2);
    __construct_array(m1F0, (void*)NNTexList_Construct, (void*)NNTexList_Destruct, 0x18, 2);
    f220 = 0; f221 = 0; f224 = 0.0f; f22C = 0; f230 = -1; f234 = -1;
    if (m174.f30 <= 0.0f) m174.f30 = 50.0f;
    if (m174.f34 <= 0.0f) m174.f34 = 5.0f;
    if (!D_00873610) D_00873610 = new StaticGimSonicReel;
    D_00873614++;
}
/* GimSonicReel_Construct was func_004157F0 (address 0x004157F0); evidence: analysis/naming/names.csv */
