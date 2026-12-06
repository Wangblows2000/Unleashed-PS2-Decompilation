#include "common.h"
struct CVector_ENM_DAY {
    u32 unk0[3];
    virtual ~CVector_ENM_DAY() {}
    virtual void unk_v1();
};
struct Q90DE90 { f32 x, y, z, w; Q90DE90() {} };
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
extern "C" u8 D_00864FB0[];
extern "C" u8 D_00864FE0[];
extern "C" {
extern void* D_00872D88;
extern s8 D_00873F8C;
extern u8 D_00948130[];
extern u8 D_00948860[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_00109F00(void* m, s32 a, BB* b);
void EnemyOpt_Construct(void* p, s32 a, s32 b, f32 c, f32 d);
void CLCube_ConstructByKind(void* p, s32 a, s32 b);
CVector_ENM_DAY func_001F9D00(const void* m);
void func_00278B40(void* p, const CVector_ENM_DAY& v);
Q90DE90 func_001F8B90(const void* m);
void func_00278BB0(void* p, const Q90DE90& q);
void func_001FA490(void* d, const void* s);
void func_001F80F0(void* p, void* q);
}
inline void* GetMgr() {
    if (!D_00872D88) {
        if (!D_00873F8C) {
            CMessageManager_Construct(D_00948130);
            func_00539F80(D_00948130, (void*)CMessageManager_Destruct, D_00948860);
            D_00873F8C = 1;
        }
        D_00872D88 = D_00948130;
    }
    return D_00872D88;
}
extern "C" u8* func_0090DE90(u8* p, s32 a, const void* m, s32 b) {
    EnemyOpt_Construct(p, 1, 0, 1.0f, 0.0f);
    *(void**)(p + 0x1C) = D_00864FB0;
    *(void**)(p + 0x48) = D_00864FE0;
    *(s32*)(p + 0x990) = 0;
    *(s32*)(p + 0x994) = 0;
    *(s32*)(p + 0x998) = b;
    *(s32*)(p + 0x99C) = 1;
    *(s32*)(p + 0x9A0) = 1;
    *(s32*)(p + 0x9A4) = 0;
    *(s32*)(p + 0x9A8) = 1;
    *(s32*)(p + 0x9AC) = 0;
    *(s32*)(p + 0x9B0) = a;
    *(s32*)(p + 0x9B4) = 0;
    *(s32*)(p + 0x9B8) = 0;
    *(s32*)(p + 0x9BC) = 0;
    CLCube_ConstructByKind(p + 0x9C4, 0, 1);
    BB* bb = (BB*)(SS*)p;
    func_00109F00(GetMgr(), 1, bb);
    func_00278B40(p, func_001F9D00(m));
    func_00278BB0(p, func_001F8B90(m));
    func_001FA490(p + 0x4D0, m);
    func_001F80F0(p, p + 0x520);
    return p;
}
