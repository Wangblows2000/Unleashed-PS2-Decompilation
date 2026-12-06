#include "common.h"
class CVector_ENM_DAY;
extern "C" void func_00517E30(CVector_ENM_DAY* v, const void* p);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const void* p) { func_00517E30(this, p); }
    virtual ~CVector_ENM_DAY() {}
};
struct Q8EB240 { f32 v[4]; };
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
struct Prm8EB240 { s32 w[0x14]; };
extern "C" u8 D_00863470[];
extern "C" u8 D_008634A0[];
extern "C" u8 D_00863520[];
extern "C" u32 D_0093ED78[];
extern "C" {
extern void* D_00872D88;
extern s8 D_00873F8C;
extern u8 D_00948130[];
extern u8 D_009486D0[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_00109F00(void* m, s32 a, BB* b);
void EnemyOpt_Construct(void* p, s32 a, s32 b, f32 c, f32 d);
void CStateMachineBase_Construct(void* p);
void CLCube_ConstructByKind(void* p, s32 a, s32 b);
void func_001FA0B0(void* m, const CVector_ENM_DAY& v);
Q8EB240 func_00516E40(const void* p);
void func_001F9E80(void* m, const Q8EB240& q);
void func_00278B20(void* p, void* q);
void func_00278B80(void* p, void* q);
void func_001F80F0(void* p, const CVector_ENM_DAY& v);
}
inline void* GetMgr() {
    if (!D_00872D88) {
        if (!D_00873F8C) {
            CMessageManager_Construct(D_00948130);
            func_00539F80(D_00948130, (void*)CMessageManager_Destruct, D_009486D0);
            D_00873F8C = 1;
        }
        D_00872D88 = D_00948130;
    }
    return D_00872D88;
}
extern "C" u8* EnmMoleCannon_Construct_ENM_DAY(u8* p, Prm8EB240* a) {
    EnemyOpt_Construct(p, 1, 0, ((volatile f32*)a)[12], ((volatile f32*)a)[13]);
    *(void**)(p + 0x1C) = D_00863470;
    *(void**)(p + 0x48) = D_008634A0;
    p[0x990] = 0;
    *(Prm8EB240*)(p + 0x994) = *a;
    u8* m = p + 0x9E4;
    CStateMachineBase_Construct(m);
    *(void**)m = D_00863520;
    *(s32*)(p + 0xA40) = a->w[0x10] == 1;
    *(s32*)(p + 0xA48) = 1;
    *(s32*)(p + 0xA4C) = 1;
    *(s32*)(p + 0xA50) = 0;
    *(s32*)(p + 0xA54) = 0;
    *(s32*)(p + 0xA58) = 0;
    p[0xA5C] = 0;
    *(s32*)(p + 0xA60) = 0;
    *(s32*)(p + 0xA64) = 0;
    CLCube_ConstructByKind(p + 0xA68, 2, 1);
    BB* bb = (BB*)(SS*)p;
    func_00109F00(GetMgr(), 1, bb);
    func_001FA0B0(p + 0x4D0, CVector_ENM_DAY(p + 0x99C));
    func_001F9E80(p + 0x4D0, func_00516E40(p + 0x9A8));
    func_00278B20(p, p + 0x99C);
    func_00278B80(p, p + 0x9A8);
    if (*(f32*)(p + 0x9DC) == 0.0f) *(f32*)(p + 0x9DC) = 20.0f;
    if (*(f32*)(p + 0x9E0) == 0.0f) *(f32*)(p + 0x9E0) = 180.0f;
    *(u32*)p = D_0093ED78[0];
    func_001F80F0(p, CVector_ENM_DAY(p + 0x99C));
    return p;
}
