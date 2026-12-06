#include "common.h"
extern "C" void func_00517E30(void* v, const void* p);
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_NIGH(const void* p) { func_00517E30(this, p); }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct Q_0093F730 { f32 v[4]; Q_0093F730() {} Q_0093F730(const Q_0093F730& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; v[3] = o.v[3]; } };
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
struct Prm_0093F730 { s32 w[0x20]; };
struct CC_002F3960 {
    u8 b;
    CC_002F3960();
    void* operator new(unsigned int n);
};
struct CO_0093FC20_008CFFC0 {
    u32 a, b;
    CO_0093FC20_008CFFC0(CC_002F3960* p);
    ~CO_0093FC20_008CFFC0();
};
extern "C" {
extern u8 D_00869F60[];
extern u8 D_00869F90[];
extern u8 D_0086A050[];
extern u8 D_00866548[];
extern const CVector_ENM_NIGH D_007A7090;
extern void* D_00872D88;
extern s8 D_00874138;
extern u8 D_00983230[];
extern u8 D_00983950[];
extern s32 D_00872A38;
void* func_000D6BD0(unsigned int n);
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_00109ED0(void* m, BB* b);
void EnemyOpt_Construct(void* p, s32 a, s32 b, f32 c, f32 d);
void CStateMachineBase_Construct(void* p);
void CLCube_ConstructByKind(void* p, s32 a, s32 b);
void CVector_Construct49(void* p);
void func_0034EEC0(void* p);
void func_00405C40(void* p, s32 a);
void func_0041BB00(void* p);
void EnmEggTyphoonNight_CEggTyphoonParam_Construct_ENM_NIGH(void* p);
Q_0093F730 func_00516E40(const void* p);
void func_001FA0B0(void* m, const CVector_ENM_NIGH& v);
void func_001F9E80(void* m, const Q_0093F730& q);
void func_00278B20(void* p, void* q);
void func_00278B80(void* p, void* q);
void func_00278A30(void* p, f32 k);
void func_008D0070(CO_0093FC20_008CFFC0* a, void* b);
void func_002F39C0(void* p);
void func_00278B10(void* p, f32 a, f32 b, f32 c);
void func_00278A20(void* p, s32 a);
s32 func_00405CD0(void* p);
void func_001F80F0(void* p, const CVector_ENM_NIGH& v);
void func_0041BBA0(void* p, s32 a, s32 b, s32 c);
}
inline void* CC_002F3960::operator new(unsigned int n) { return func_000D6BD0(n); }
inline void* GetMgr() {
    if (!D_00872D88) {
        if (!D_00874138) {
            CMessageManager_Construct(D_00983230);
            func_00539F80(D_00983230, (void*)CMessageManager_Destruct, D_00983950);
            D_00874138 = 1;
        }
        D_00872D88 = D_00983230;
    }
    return D_00872D88;
}
static inline void vdef(u8* v) {
    *(void**)(v + 0xC) = D_00866548;
    func_001F94C0(v);
}
static inline void vcopyg(u8* v, const CVector_ENM_NIGH& s) {
    *(void**)(v + 0xC) = D_00866548;
    func_001F9760(v, &s);
}
static inline void vcopy(u8* v, const CVector_ENM_NIGH& s) {
    *(void**)(v + 0xC) = *(void**)((u8*)&s + 0xC);
    func_001F9760(v, &s);
}
extern "C" u8* EnmEggTyphoonNight_Construct_ENM_NIGH(u8* p, u8* a) {
    EnemyOpt_Construct(p, 1, *(s32*)(a + 0x2C), ((volatile f32*)a)[12], ((volatile f32*)a)[13]);
    *(void**)(p + 0x1C) = D_00869F60;
    *(void**)(p + 0x48) = D_00869F90;
    p[0x990] = 0;
    *(Prm_0093F730*)(p + 0x994) = *(Prm_0093F730*)a;
    *(s32*)(p + 0xA14) = -1;
    *(s32*)(p + 0xA18) = 0;
    *(s32*)(p + 0xA1C) = -1;
    {
        u8* q = p + 0xA20;
        CStateMachineBase_Construct(q);
        *(void**)q = D_0086A050;
    }
    *(s32*)(p + 0xA78) = 0;
    *(f32*)(p + 0xA7C) = *(f32*)(a + 0x60);
    *(s32*)(p + 0xA80) = 0;
    *(s32*)(p + 0xA84) = 0;
    vdef(p + 0xA90);
    vdef(p + 0xAA0);
    vcopy(p + 0xAB0, CVector_ENM_NIGH(0.0f, 0.0f, 0.0f));
    *(s32*)(p + 0xAD0) = 0;
    *(s32*)(p + 0xAD4) = 1;
    *(s32*)(p + 0xAD8) = 0;
    *(s32*)(p + 0xADC) = 0;
    *(s32*)(p + 0xAE0) = 0;
    CLCube_ConstructByKind(p + 0xAE4, 0, 1);
    CVector_Construct49(p + 0xAF0);
    vdef(p + 0xB20);
    vdef(p + 0xB30);
    *(s32*)(p + 0xB40) = 0;
    *(s32*)(p + 0xB90) = 0;
    func_0034EEC0(p + 0xBA0);
    *(s32*)(p + 0xC30) = 0;
    *(s32*)(p + 0xC34) = 0;
    *(s32*)(p + 0xC38) = 0;
    *(s32*)(p + 0xC3C) = 0;
    *(s32*)(p + 0xC40) = 0;
    *(s32*)(p + 0xC44) = 0;
    *(s32*)(p + 0xC48) = 0;
    vcopyg(p + 0xC50, D_007A7090);
    p[0xC64] = 0;
    *(s32*)(p + 0xC68) = 0;
    func_00405C40(p + 0xC6C, *(s32*)(a + 0x44));
    func_0041BB00(p + 0xC74);
    *(s32*)(p + 0xC80) = -1;
    *(s32*)(p + 0xC84) = -1;
    *(s32*)(p + 0xC88) = -1;
    *(s32*)(p + 0xC8C) = 0;
    *(s32*)(p + 0xC90) = 0;
    *(s32*)(p + 0xC94) = 0;
    EnmEggTyphoonNight_CEggTyphoonParam_Construct_ENM_NIGH(p + 0xC98);
    CVector_ENM_NIGH v(p + 0x99C);
    Q_0093F730 q = func_00516E40(p + 0x9A8);
    BB* bb = (BB*)(SS*)p;
    func_00109ED0(GetMgr(), bb);
    func_001FA0B0(p + 0x4D0, CVector_ENM_NIGH(p + 0x99C));
    func_001F9E80(p + 0x4D0, func_00516E40(p + 0x9A8));
    func_001FA0B0(p + 0xB50, CVector_ENM_NIGH(p + 0x99C));
    func_001F9E80(p + 0xB50, func_00516E40(p + 0x9A8));
    func_00278B20(p, p + 0x99C);
    func_00278B80(p, p + 0x9A8);
    func_00278A30(p, *(f32*)(p + 0x9C4));
    {
        CO_0093FC20_008CFFC0 t(new CC_002F3960);
        func_008D0070(&t, p + 0xC8C);
    }
    func_002F39C0(*(void**)(p + 0xC8C));
    func_00278B10(p, 1.0f, 1.0f, 1.0f);
    func_00278A20(p, *(s32*)(p + 0xC4));
    if (*(s32*)(p + 0xC4)) p[0xC64] = 1;
    if (!func_00405CD0(p + 0xC6C)) p[0xC64] = 1;
    *(s32*)p = D_00872A38;
    func_001F80F0(p, CVector_ENM_NIGH(p + 0x99C));
    func_0041BBA0(p + 0xC74, 0x12, 0, 0);
    return p;
}
