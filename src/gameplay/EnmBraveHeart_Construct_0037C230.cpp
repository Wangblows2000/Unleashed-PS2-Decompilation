#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct B70 { u32 d[28]; };
struct Prm { char pad0[0x2C]; s32 n2C; f32 f30; f32 f34; char pad1[0x44 - 0x38]; s32 n44; char pad2[0x70 - 0x48]; };
extern S509 D_0087C7C0;
extern W19B D_00890CB0;
extern S509* D_00872D88;
extern s8 D_00872D50;
extern "C" u8 D_008551D0[];
extern "C" u8 D_00855200[];
extern "C" u8 D_00855280[];
extern "C" u8 D_0084A2C0[];
extern "C" void* D_007ECDB8[];
extern "C" void EnemyOpt_Construct(void* t, f32 x, f32 y, s32 a, s32 b);
extern "C" void func_001F94C0(void* v);
extern "C" void func_002F37A0(void* p);
extern "C" void func_00406020(void* p);
extern "C" void func_00405C40(void* p, s32 a);
extern "C" void func_0041BB00(void* p);
extern "C" void CStateMachineBase_Construct(void* p);
extern "C" void func_0034EEC0(void* p);
extern "C" void func_0029BB30(void* p);
extern "C" void CVector_Construct50(void* p);
extern "C" void CVector_Construct49(void* p);
extern "C" void CLCube_ConstructByKind(void* p, s32 a, s32 b);
extern "C" void func_00303F30(void* p);
extern "C" void CMessageManager_Construct(S509*);
extern "C" void CMessageManager_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_00109F00(S509*, int, void*);
extern "C" void func_0037CD40(void* t);
extern "C" void func_0037CA40(void* t);
extern "C" void func_0037CDA0(void* t);
extern "C" void func_0037CF70(void* t);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void* func_002F3960(void* p);
class CD_0016A4D0 { public: char b[8]; ~CD_0016A4D0(); };
extern "C" CD_0016A4D0 func_0037C5F0(void* p);
extern "C" void func_0016AE60(const CD_0016A4D0& h, void* dst);
extern "C" void func_002F39C0(s32 a);
extern "C" void func_001F80F0(void* t, void* p);
extern "C" void func_00278400(void* t, void* u, void* p, void* q, f32 f);
extern "C" void func_00278A20(void* t, s32 a);
extern "C" s32 func_00405CD0(void* p);
#define VAT(o) (*(void**)(t + (o)))
extern "C" char* EnmBraveHeart_Construct(char* t, Prm* p) {
    EnemyOpt_Construct(t, p->f30, p->f34, 1, p->n2C);
    VAT(0x1C) = D_008551D0;
    VAT(0x48) = D_00855200;
    t[0x990] = 0;
    *(B70*)(t + 0x994) = *(B70*)p;
    *(s32*)(t + 0xA04) = 0;
    *(s32*)(t + 0xA08) = 0;
    VAT(0xA5C) = D_0084A2C0; func_001F94C0(t + 0xA50);
    VAT(0xA6C) = D_0084A2C0; func_001F94C0(t + 0xA60);
    VAT(0xA7C) = D_0084A2C0; func_001F94C0(t + 0xA70);
    VAT(0xA8C) = D_0084A2C0; func_001F94C0(t + 0xA80);
    VAT(0xA9C) = D_0084A2C0; func_001F94C0(t + 0xA90);
    VAT(0xAAC) = D_0084A2C0; func_001F94C0(t + 0xAA0);
    VAT(0xABC) = D_0084A2C0; func_001F94C0(t + 0xAB0);
    VAT(0xACC) = D_0084A2C0; func_001F94C0(t + 0xAC0);
    VAT(0xADC) = D_0084A2C0; func_001F94C0(t + 0xAD0);
    VAT(0xAEC) = D_0084A2C0; func_001F94C0(t + 0xAE0);
    func_002F37A0(t + 0xBB0);
    func_00406020(t + 0xBB4);
    func_00405C40(t + 0xBF0, p->n44);
    func_0041BB00(t + 0xBF8);
    {
        char* c = t + 0xC04;
        CStateMachineBase_Construct(c);
        *(void**)c = D_00855280;
    }
    func_0034EEC0(t + 0xC60);
    func_0029BB30(t + 0xCB0);
    CVector_Construct50(t + 0xCF0);
    CVector_Construct49(t + 0xD90);
    CLCube_ConstructByKind(t + 0xDC4, 0, 1);
    func_00303F30(t + 0xDCC);
    VAT(0) = D_007ECDB8[0];
    char* m = t;
    if (t) m = t + 0x20;
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(&D_0087C7C0);
            func_00539F80(&D_0087C7C0, CMessageManager_Destruct, &D_00890CB0);
            D_00872D50 = 1;
        }
        D_00872D88 = &D_0087C7C0;
    }
    func_00109F00(D_00872D88, 1, m);
    func_0037CD40(t);
    func_0037CA40(t);
    func_0037CDA0(t);
    func_0037CF70(t);
    void* q = func_000D6BD0(1);
    if (q) q = func_002F3960(q);
    func_0016AE60(func_0037C5F0(q), t + 0xA04);
    func_002F39C0(*(s32*)(t + 0xA04));
    func_001F80F0(t, t + 0x520);
    func_00278400(t, t, t + 0x520, t + 0x530, *(f32*)(t + 0x9E8));
    func_00278A20(t, *(s32*)(t + 0xC4));
    if (*(s32*)(t + 0xC4) != 0) t[0xB0C] = 1;
    if (func_00405CD0(t + 0xBF0) == 0) t[0xB0C] = 1;
    return t;
}
/* EnmBraveHeart_Construct was func_0037C230 (address 0x0037C230); evidence: analysis/naming/names.csv */
