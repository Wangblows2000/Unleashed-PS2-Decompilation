#include "common.h"
class CVector_ENM_DAY;
extern "C" void func_00517E30(CVector_ENM_DAY* v, const void* p);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const void* p) { func_00517E30(this, p); }
    virtual ~CVector_ENM_DAY() {}
};
struct Q8E7B80 { f32 v[4]; };
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
struct Prm8E7B80 { s32 w[0x16]; };
extern "C" u8 D_00863160[];
extern "C" u8 D_00863190[];
extern "C" u8 D_00863210[];
extern "C" u8 D_008621F8[];
extern "C" u8 D_007C2DD0[];
extern "C" u32 D_0093E788[];
extern "C" {
extern void* D_00872D88;
extern s8 D_00873F8C;
extern u8 D_00948130[];
extern u8 D_00948680[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_00109F00(void* m, s32 a, BB* b);
void EnemyOpt_Construct(void* p, s32 a, s32 b, f32 c, f32 d);
void CStateMachineBase_Construct(void* p);
void func_001F94C0(void* v);
void func_001F9760(void* d, const void* s);
void CLCube_ConstructByKind(void* p, s32 a, s32 b);
void func_001FA0B0(void* m, const CVector_ENM_DAY& v);
Q8E7B80 func_00516E40(const void* p);
void func_001F9E80(void* m, const Q8E7B80& q);
void func_00278B20(void* p, void* q);
void func_00278B80(void* p, void* q);
void func_00279180(void* p);
void func_00278400(void* o, void* p, const CVector_ENM_DAY& v, const Q8E7B80& q, f32 f);
void func_001F80F0(void* p, void* q);
}
inline void* GetMgr() {
    if (!D_00872D88) {
        if (!D_00873F8C) {
            CMessageManager_Construct(D_00948130);
            func_00539F80(D_00948130, (void*)CMessageManager_Destruct, D_00948680);
            D_00873F8C = 1;
        }
        D_00872D88 = D_00948130;
    }
    return D_00872D88;
}
extern "C" u8* EnmThunderBall_Construct_ENM_DAY(u8* p, Prm8E7B80* a) {
    EnemyOpt_Construct(p, 1, 0, ((volatile f32*)a)[12], ((volatile f32*)a)[13]);
    *(void**)(p + 0x1C) = D_00863160;
    *(void**)(p + 0x48) = D_00863190;
    p[0x990] = 0;
    *(Prm8E7B80*)(p + 0x994) = *a;
    *(s32*)(p + 0x9EC) = 0;
    *(s32*)(p + 0x9F0) = 0;
    *(s32*)(p + 0x9F4) = 0;
    u8* m = p + 0x9F8;
    CStateMachineBase_Construct(m);
    *(void**)m = D_00863210;
    *(void**)(p + 0xA5C) = D_008621F8;
    func_001F94C0(p + 0xA50);
    *(void**)(p + 0xA6C) = D_008621F8;
    func_001F9760(p + 0xA60, D_007C2DD0);
    *(s32*)(p + 0xA70) = 1;
    *(s32*)(p + 0xA74) = 0;
    *(s32*)(p + 0xA78) = -1;
    *(s32*)(p + 0xA7C) = -1;
    CLCube_ConstructByKind(p + 0xA80, 0, 1);
    BB* bb = (BB*)(SS*)p;
    func_00109F00(GetMgr(), 1, bb);
    func_001FA0B0(p + 0x4D0, CVector_ENM_DAY(p + 0x99C));
    func_001F9E80(p + 0x4D0, func_00516E40(p + 0x9A8));
    func_00278B20(p, p + 0x99C);
    func_00278B80(p, p + 0x9A8);
    func_00279180(p);
    func_00278400(p, p, CVector_ENM_DAY(p + 0x99C), func_00516E40(p + 0x9A8), *(f32*)(p + 0x9DC));
    *(u32*)p = D_0093E788[0];
    func_001F80F0(p, p + 0x520);
    return p;
}
