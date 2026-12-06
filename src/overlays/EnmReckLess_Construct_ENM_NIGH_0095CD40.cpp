#include "common.h"
extern "C" void func_001F94C0(void* v);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" u8 D_00866548[];
inline void CV(u8* v) { *(void**)(v + 0xC) = D_00866548; func_001F94C0(v); }
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
struct PrmW { u32 w[0x1F]; };
struct Prm { u32 w[0xB]; s32 i2C; f32 f30; f32 f34; u32 w38[3]; s32 i44; u32 w48[0x1F - 0x12]; };
struct PrmH { u8 p0[0x2C]; s32 u2C; f32 u30; f32 u34; u8 p38[0x44 - 0x38]; s32 u44; };
extern "C" void* func_000D6BD0(unsigned int n);
struct CC_002F3960 {
    char c;
    CC_002F3960();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct CO_0095D100_008CFFC0 {
    u32 w[2];
    CO_0095D100_008CFFC0(CC_002F3960* p);
    ~CO_0095D100_008CFFC0();
};
extern "C" {
extern u8 D_0086AEA0[];
extern u8 D_0086AED0[];
extern u8 D_0086AF50[];
extern void* D_00980BA8[];
extern void* D_00872D88;
extern s8 D_00874138;
extern u8 D_00983230[];
extern u8 D_00983A20[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_00109F00(void* m, s32 a, BB* b);
void EnemyOpt_Construct(void* p, s32 a, s32 b, f32 c, f32 d);
void func_0034EEC0(void* p);
void func_002F37A0(void* p);
void func_00406020(void* p);
void func_00405C40(void* p, s32 a);
void func_0041BB00(void* p);
void CStateMachineBase_Construct(void* p);
void CVector_Construct49(void* p);
void CLCube_ConstructByKind(void* p, s32 a, s32 b);
void func_00303F30(void* p);
void func_0095D680(void* p);
void func_0095D740(void* p);
void func_0095D980(void* p);
void func_0095D450(void* p);
void func_0095E160(void* p);
void CVector_Construct50(void* p);
void func_008D0070(CO_0095D100_008CFFC0* t, void* d);
void func_002F39C0(void* p);
void func_001F80F0(void* p, void* q);
void func_00278400(void* p, void* a, void* b, void* c, f32 k);
void func_00278A20(void* p, s32 a);
s32 func_00405CD0(void* p);
}
inline void* GetMgr() {
    if (!D_00872D88) {
        if (!D_00874138) {
            CMessageManager_Construct(D_00983230);
            func_00539F80(D_00983230, (void*)CMessageManager_Destruct, D_00983A20);
            D_00874138 = 1;
        }
        D_00872D88 = D_00983230;
    }
    return D_00872D88;
}
extern "C" u8* EnmReckLess_Construct_ENM_NIGH(u8* p, Prm* prm) {
    EnemyOpt_Construct(p, 1, prm->i2C, *(volatile f32*)&prm->f30, *(volatile f32*)&prm->f34);
    *(void**)(p + 0x1C) = D_0086AEA0;
    *(void**)(p + 0x48) = D_0086AED0;
    *(u8*)(p + 0x990) = 0;
    *(PrmW*)(p + 0x994) = *(PrmW*)prm;
    *(s32*)(p + 0xA10) = 0;
    *(s32*)(p + 0xA14) = 0;
    CV(p + 0xA70);
    CV(p + 0xA80);
    CV(p + 0xA90);
    CV(p + 0xAA0);
    CV(p + 0xAB0);
    CV(p + 0xAC0);
    CV(p + 0xAD0);
    CV(p + 0xAE0);
    CV(p + 0xAF0);
    CV(p + 0xB00);
    func_0034EEC0(p + 0xBC0);
    func_002F37A0(p + 0xC10);
    func_00406020(p + 0xC14);
    func_00405C40(p + 0xC28, prm->i44);
    func_0041BB00(p + 0xC30);
    u8* q = p + 0xC3C;
    CStateMachineBase_Construct(q);
    *(void**)q = D_0086AF50;
    CVector_Construct49(p + 0xCB0);
    CLCube_ConstructByKind(p + 0xCE0, 0, 1);
    CVector_Construct50(p + 0xCF0);
    func_00303F30(p + 0xD80);
    *(void**)p = D_00980BA8[0];
    func_00109F00(GetMgr(), 1, (BB*)(SS*)p);
    func_0095D680(p);
    func_0095D740(p);
    func_0095D980(p);
    func_0095D450(p);
    func_0095E160(p);
    {
        CO_0095D100_008CFFC0 t(new CC_002F3960);
        func_008D0070(&t, p + 0xA10);
    }
    func_002F39C0(*(void**)(p + 0xA10));
    func_001F80F0(p, p + 0x520);
    func_00278400(p, p, p + 0x520, p + 0x530, *(f32*)(p + 0xA04));
    func_00278A20(p, *(s32*)(p + 0xC4));
    if (*(s32*)(p + 0xC4)) *(u8*)(p + 0xB20) = 1;
    if (!func_00405CD0(p + 0xC28)) *(u8*)(p + 0xB20) = 1;
    return p;
}
