#include "common.h"
extern "C" {
void TMainTask_Construct(void* p);
void TMainTask_Destruct();
void func_00539F80(void* p, void* a, void* b);
void* func_000E5540(void* p, int n);
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct();
void func_00109F00(void* p, int n, void* q);
void* func_001F7DA0(int n);
char* func_000FDA10(void* p, int n);
void func_0023AD20(void* p);
void func_0023AF90(void* p, int a, int b);
void func_001F94C0(void* p);
}
extern u8 D_00877120[]; extern u8 D_008981C0[];
extern void* D_00872CD8; extern s8 D_00872C48;
extern u8 D_0087C7C0[]; extern u8 D_008981D0[];
extern void* D_00872D88; extern s8 D_00872D50;
extern s32 D_00872FA4;
extern char D_007FF1E0[];
static inline void* get1() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008981C0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
static inline void* get2() {
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(D_0087C7C0);
            func_00539F80(D_0087C7C0, (void*)CMessageManager_Destruct, D_008981D0);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    return D_00872D88;
}
struct CO_000DCC90_000D2760 {
    u32 w0; char c[4]; char* p;
    CO_000DCC90_000D2760(char* s);
    CO_000DCC90_000D2760(const CO_000DCC90_000D2760&);
    ~CO_000DCC90_000D2760();
};
class CC_001FA490 { public: char b[0x40]; CC_001FA490(const CC_001FA490&); };
extern CC_001FA490 D_007C2DE0;
extern "C" CC_001FA490 func_001FA500(CC_001FA490* a, CC_001FA490* b);
class CC_NNMotionObject { public: virtual void v0(); virtual void v1(); virtual void v2(int); char pad[0x13C]; CC_NNMotionObject(); };
class CC_NNTexList { public: char pad[0x18]; CC_NNTexList(); };
class CC_DisplayerBase_2 { public: char pad[0x30]; CC_DisplayerBase_2(); };
extern "C" void func_000DA520(CC_NNTexList* p, CC_NNMotionObject* q, char* r);
class CVector { public: f32 x, y, z; virtual ~CVector(); CVector() { func_001F94C0(this); } };
class B1 { public: char pad[0x1C]; virtual void u0(); virtual void k1(); virtual void k2(); virtual void k3(); virtual void k4(); virtual void k5(); virtual void k6(); virtual void k7(); virtual void k8(); virtual void k9(); };
class B2 { public: char pad[0x28]; virtual void w0(); };
class CC_CGameObject3D : public B1, public B2 { public: char f4C[4]; CC_CGameObject3D(void* r); };
class CSonicBossShot;
extern "C" s32 func_0023AD70(CSonicBossShot* s, const CO_000DCC90_000D2760& n, s32 a, s32 b, const CC_001FA490& m);
class CSonicBossShot : public CC_CGameObject3D {
public:
    CC_NNMotionObject m50;
    CC_NNTexList m190;
    s32 f1A8;
    s32 f1AC;
    CC_DisplayerBase_2 m1B0;
    CC_001FA490 m1E0;
    CC_001FA490 m220;
    s32 f260;
    char f264[0xC];
    CVector m270;
    s32 f280;
    u8 f284;
    virtual void u0();
    CSonicBossShot(s32 a);
};
CSonicBossShot::CSonicBossShot(s32 a) : CC_CGameObject3D(func_000E5540(get1(), 7)), f1A8(0), f1AC(a),
    m1E0(D_007C2DE0), m220(D_007C2DE0), f260(-1), f280(0), f284(0) {
    func_00109F00(get2(), 1, (B2*)this);
    void* s0 = func_001F7DA0(0x12);
    m50.v2(*(int*)(func_000FDA10(func_000FDA10(s0, 0), 0) + 0x14));
    func_000DA520(&m190, &m50, func_000FDA10(s0, 1));
    if (a) {
        func_0023AD20(this);
        CC_001FA490 m = func_001FA500(&m1E0, &m220);
        f260 = func_0023AD70(this, D_007FF1E0, f1AC, D_00872FA4, m);
        func_0023AF90(this, f260, 0);
    }
}
/* CSonicBossShot_Construct was func_0048F5A0 (address 0x0048F5A0); evidence: analysis/naming/names.csv */
