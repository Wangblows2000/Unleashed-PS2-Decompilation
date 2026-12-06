#include "common.h"
extern "C" {
extern void* D_00872D88;
extern s8 D_00874354;
extern u8 D_009A6480[];
extern u8 D_009A6900[];
extern u8 D_0086D330[];
extern u8 D_0086D360[];
extern u8 D_0086CAC8[];
extern u8 D_007C2DE0[];
extern char* const D_009A5708[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
void func_00109F00(void* m, s32 a, void* b);
void Enemy_Construct2(void* p, s32 a, f32 x, f32 y);
void DisplayerBase_Construct2(void* p);
void func_001F94C0(void* p);
void func_001FA490(void* d, const void* s);
void func_001FA0B0(void* d, const void* s);
}
static inline void* Mgr1() {
    if (!D_00872D88) {
        if (!D_00874354) {
            CMessageManager_Construct(D_009A6480);
            func_00539F80(D_009A6480, (void*)CMessageManager_Destruct, D_009A6900);
            D_00874354 = 1;
        }
        D_00872D88 = D_009A6480;
    }
    return D_00872D88;
}
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
};
extern "C" CVector_MORAY func_00984220(CVector_MORAY*, const CVector_MORAY*);
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
extern "C" char* BossResetAttack_Construct_MORAY(char* p, s32 a, const CVector_MORAY* v, f32 f) {
    Enemy_Construct2(p, 0, 0.0f, 0.0f);
    *(void**)(p + 0x1C) = D_0086D330;
    *(void**)(p + 0x48) = D_0086D360;
    *(u8*)(p + 0x590) = 0;
    DisplayerBase_Construct2(p + 0x594);
    *(s32*)(p + 0x5C0) = 0;
    *(s32*)(p + 0x5C4) = 0;
    *(void**)(p + 0x5DC) = D_0086CAC8;
    func_001F94C0(p + 0x5D0);
    *(s32*)(p + 0x5E0) = 0;
    *(s32*)(p + 0x5E4) = a;
    *(char**)p = D_009A5708[0];
    func_00109F00(Mgr1(), 1, (BB*)(SS*)p);
    *(f32*)(p + 0x5C8) = f;
    func_00984220((CVector_MORAY*)(p + 0x520), v);
    func_001FA490(p + 0x4D0, D_007C2DE0);
    func_001FA0B0(p + 0x4D0, p + 0x520);
    return p;
}
