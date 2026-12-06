#include "common.h"
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001F94C0(void*);
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY() { func_001F94C0(this); }
    CVector_MORAY(const CVector_MORAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_MORAY() {}
};
struct M { u8 b[64]; };
struct P { CVector_MORAY v0; CVector_MORAY v1; s32 a; s32 b; f32 c; f32 d; f32 e; };
extern "C" void Enemy_Construct(void*);
extern "C" u8 D_0086CC50[];
extern "C" u8 D_0086CC80[];
struct Bs {
    s32 u0; u8 p4[0x4D0 - 4]; M u4D0; u8 p510[0x10]; u8 u520[0x10]; u8 p530[0x590 - 0x530];
    Bs() {
        Enemy_Construct(this);
        *(void**)((char*)this + 0x1C) = D_0086CC50;
        *(void**)((char*)this + 0x48) = D_0086CC80;
    }
};
extern "C" CVector_MORAY D_007C2DD0;
extern "C" u8 D_007C2DE0[];
extern "C" u8 D_007C2DC0[];
extern "C" const s32 D_009A42C0[];
extern "C" void* D_00872D88;
extern "C" s8 D_00874354;
extern "C" u8 D_009A6480[];
extern "C" u8 D_009A64D0[];
extern "C" void CMessageManager_Construct(void*);
extern "C" void CMessageManager_Destruct();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_00109F00(void*, s32, void*);
extern "C" CVector_MORAY func_00984220(const CVector_MORAY*, const CVector_MORAY*);
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001F9E80(M*, const void*);
extern "C" void func_001FA0B0(M*, const CVector_MORAY*);
static inline void* mgr() {
    if (D_00872D88 == 0) {
        if (D_00874354 == 0) {
            CMessageManager_Construct(D_009A6480);
            func_00539F80(D_009A6480, (void*)CMessageManager_Destruct, D_009A64D0);
            D_00874354 = 1;
        }
        D_00872D88 = D_009A6480;
    }
    return D_00872D88;
}
struct BossIceBall : public Bs {
    P u590; u8 p5C4[0x5D0 - 0x5C4];
    s32 u5D0; s32 u5D4; u8 p5D8[8];
    CVector_MORAY u5E0; CVector_MORAY u5F0; CVector_MORAY u600; CVector_MORAY u610; CVector_MORAY u620;
    s32 u630; s32 u634; u8 p638[8]; s32 u640; s32 u644; s32 u648; u8 p64C[4]; u32 u650;
    s32 u654; s32 u658; s32 u65C; s32 u660; s32 u664; s32 u668; s32 u66C; u8 u670;
    BossIceBall(const P& p);
};
BossIceBall::BossIceBall(const P& p)
    : u590(p), u5D0(0), u5D4(0), u5E0(D_007C2DD0), u5F0(D_007C2DD0), u600(D_007C2DD0),
      u630(0), u634(0), u640(-1), u644(-1), u648(-1),
      u654(0), u658(0), u65C(0), u660(0), u664(0), u668(0), u66C(0), u670(0)
{
    u0 = D_009A42C0[0];
    char* b = (char*)this;
    if (this) b = (char*)this + 0x20;
    func_00109F00(mgr(), 1, b);
    u650 = (u32)u590.e;
    func_00984220((CVector_MORAY*)u520, &u590.v0);
    func_00984220(&u610, &u590.v1);
    func_001FA490(&u4D0, D_007C2DE0);
    func_001F9E80(&u4D0, D_007C2DC0);
    func_001FA0B0(&u4D0, (CVector_MORAY*)u520);
}
