#include "common.h"
class CVector_ENM_DAY;
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& s) { func_001F9760(this, &s); }
    virtual ~CVector_ENM_DAY() {}
};
struct QEF260 { f32 x, y, z, w; };
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
struct PEF260 {
    QEF260 q;
    u8 v10[0x10];
    u8 m20[0x40];
    u8 v60[0x10];
    u8 v70[0x10];
    f32 f80, f84, f88;
    s32 i8C, i90, i94;
};
extern "C" u8 D_00863670[];
extern "C" u8 D_008636A0[];
extern "C" u8 D_008621F8[];
extern "C" u8 D_007C2DD0[];
extern "C" u32 D_0093F668[];
extern "C" {
extern void* D_00872D88;
extern s8 D_00873F8C;
extern u8 D_00948130[];
extern u8 D_00948710[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_00109F00(void* m, s32 a, BB* b);
void Enemy_Construct2(void* p, s32 a, f32 b, f32 c);
void DisplayerBase_Construct2(void* p);
void func_001FA490(void* d, const void* s);
void func_001F94C0(void* v);
void CLCube_ConstructByKind(void* p, s32 a, s32 b);
void func_00278B40(void* p, const CVector_ENM_DAY& v);
void func_00278BB0(void* p, const QEF260& q);
void func_008EF820(void* p);
void func_001F80F0(void* p, const CVector_ENM_DAY& v);
}
inline void* GetMgr() {
    if (!D_00872D88) {
        if (!D_00873F8C) {
            CMessageManager_Construct(D_00948130);
            func_00539F80(D_00948130, (void*)CMessageManager_Destruct, D_00948710);
            D_00873F8C = 1;
        }
        D_00872D88 = D_00948130;
    }
    return D_00872D88;
}
static inline void vcopy(u8* d, const void* s) {
    *(void**)(d + 0xC) = D_008621F8;
    func_001F9760(d, s);
}
extern "C" u8* EnmMoleCannonBullet_Construct_ENM_DAY(u8* p, PEF260* a) {
    Enemy_Construct2(p, 0, 0.0f, 0.0f);
    *(void**)(p + 0x1C) = D_00863670;
    *(void**)(p + 0x48) = D_008636A0;
    p[0x590] = 0;
    *(s32*)(p + 0x594) = 0;
    DisplayerBase_Construct2(p + 0x598);
    PEF260* d = (PEF260*)(p + 0x5D0);
    d->q = a->q;
    vcopy(d->v10, a->v10);
    func_001FA490(d->m20, a->m20);
    vcopy(d->v60, a->v60);
    vcopy(d->v70, a->v70);
    d->f80 = a->f80;
    d->f84 = a->f84;
    d->f88 = a->f88;
    d->i8C = a->i8C;
    d->i90 = a->i90;
    d->i94 = a->i94;
    *(s32*)(p + 0x670) = 0;
    *(s32*)(p + 0x674) = 1;
    vcopy(p + 0x680, D_007C2DD0);
    vcopy(p + 0x690, D_007C2DD0);
    *(void**)(p + 0x6AC) = D_008621F8;
    func_001F94C0(p + 0x6A0);
    CLCube_ConstructByKind(p + 0x6B0, 0, 1);
    BB* bb = (BB*)(SS*)p;
    func_00109F00(GetMgr(), 1, bb);
    CVector_ENM_DAY t(*(CVector_ENM_DAY*)(p + 0x5E0));
    QEF260 q;
    q = *(QEF260*)(p + 0x5D0);
    func_00278B40(p, t);
    func_00278BB0(p, q);
    func_008EF820(p);
    func_001F80F0(p, t);
    *(u32*)p = D_0093F668[0];
    return p;
}
