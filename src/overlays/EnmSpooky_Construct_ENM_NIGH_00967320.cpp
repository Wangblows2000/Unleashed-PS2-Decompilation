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
struct PrmW { u32 w[0x1B]; };
struct Prm { u32 w[0xB]; s32 i2C; f32 f30; f32 f34; u32 w38[3]; s32 i44; u32 w48[0x1B - 0x12]; };
struct PrmH { u8 p0[0x2C]; s32 u2C; f32 u30; f32 u34; u8 p38[0x44 - 0x38]; s32 u44; };
extern "C" void* func_000D6BD0(unsigned int n);
struct CC_002F3960 {
    char c;
    CC_002F3960();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct CO_00967690_008CFFC0 {
    u32 w[2];
    CO_00967690_008CFFC0(CC_002F3960* p);
    ~CO_00967690_008CFFC0();
};
extern "C" {
extern u8 D_0086B430[];
extern u8 D_0086B460[];
extern u8 D_0086B4E0[];
extern void* D_00981C40[];
extern void* D_00872D88;
extern s8 D_00874138;
extern u8 D_00983230[];
extern u8 D_00983A80[];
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
void func_00967BC0(void* p);
void func_00967C80(void* p);
void func_00967EC0(void* p);
void func_00967980(void* p);
void func_008D0070(CO_00967690_008CFFC0* t, void* d);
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
            func_00539F80(D_00983230, (void*)CMessageManager_Destruct, D_00983A80);
            D_00874138 = 1;
        }
        D_00872D88 = D_00983230;
    }
    return D_00872D88;
}
extern "C" u8* EnmSpooky_Construct_ENM_NIGH(u8* p, Prm* prm) {
    EnemyOpt_Construct(p, 1, prm->i2C, *(volatile f32*)&prm->f30, *(volatile f32*)&prm->f34);
    *(void**)(p + 0x1C) = D_0086B430;
    *(void**)(p + 0x48) = D_0086B460;
    *(u8*)(p + 0x990) = 0;
    *(PrmW*)(p + 0x994) = *(PrmW*)prm;
    *(s32*)(p + 0xA00) = 0;
    *(s32*)(p + 0xA04) = 0;
    CV(p + 0xA50);
    CV(p + 0xA60);
    CV(p + 0xA70);
    CV(p + 0xA80);
    CV(p + 0xA90);
    CV(p + 0xAA0);
    CV(p + 0xAB0);
    func_0034EEC0(p + 0xB70);
    func_002F37A0(p + 0xBC0);
    func_00406020(p + 0xBC4);
    func_00405C40(p + 0xBD8, prm->i44);
    func_0041BB00(p + 0xBE0);
    u8* q = p + 0xBEC;
    CStateMachineBase_Construct(q);
    *(void**)q = D_0086B4E0;
    CVector_Construct49(p + 0xC60);
    CLCube_ConstructByKind(p + 0xC90, 0, 1);
    func_00303F30(p + 0xC98);
    *(void**)p = D_00981C40[0];
    func_00109F00(GetMgr(), 1, (BB*)(SS*)p);
    func_00967BC0(p);
    func_00967C80(p);
    func_00967EC0(p);
    func_00967980(p);
    {
        CO_00967690_008CFFC0 t(new CC_002F3960);
        func_008D0070(&t, p + 0xA00);
    }
    func_002F39C0(*(void**)(p + 0xA00));
    func_001F80F0(p, p + 0x520);
    func_00278400(p, p, p + 0x520, p + 0x530, *(f32*)(p + 0x9EC));
    func_00278A20(p, *(s32*)(p + 0xC4));
    if (*(s32*)(p + 0xC4)) *(u8*)(p + 0xAD8) = 1;
    if (!func_00405CD0(p + 0xBD8)) *(u8*)(p + 0xAD8) = 1;
    return p;
}
