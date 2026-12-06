#include "common.h"
extern "C" {
extern void* D_00872D88;
extern s8 D_00874454;
extern u8 D_009A0030[];
extern u8 D_009A02E0[];
extern u8 D_007C2DE0[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_00109F00(void*, s32, void*);
void EnemyShotBase_Construct(void*);
void func_001F94C0(void*);
void func_001FA490(void*, const void*);
void func_001F9E80(void*, const void*);
void func_001FA0B0(void*, const void*);
void func_00999A30(void*, const void*);
void func_00279180(void*);
}
static inline void* Mgr3() {
    if (!D_00872D88) {
        if (!D_00874454) {
            CMessageManager_Construct(D_009A0030);
            func_00539F80(D_009A0030, (void*)CMessageManager_Destruct, D_009A02E0);
            D_00874454 = 1;
        }
        D_00872D88 = D_009A0030;
    }
    return D_00872D88;
}
class CVector_GAIA_2ND { public: f32 x, y, z; CVector_GAIA_2ND() { func_001F94C0(this); } virtual ~CVector_GAIA_2ND() {} };
class CD_009853A0 { public: f32 x, y, z; virtual ~CD_009853A0(); };
extern "C" CVector_GAIA_2ND func_009853F0(void*, const void*);
namespace N { extern "C" CD_009853A0 func_009853F0(void*, const void*); }
struct P { char p0[0x10]; u8 v10[0x10]; u8 v20[0x10]; u8 v30[0x10]; s32 a40; f32 a44; s32 a48; f32 a4C; s32 a50; s32 a54; };
class A { public: char pa[0x1C]; virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); };
class B { public: char pb[0x28]; virtual void b0(); };
class CC_EnemyShotBase : public A, public B {
public:
    char pc[0x4D0 - 0x4C]; u8 mtx[0x40]; char p510[0x10]; u8 v520[0x10]; char p530[0x70]; u8 v5A0[0x10]; char p5B0[0x30];
    s32 x5E0; s32 x5E4; char p5E8[0xE70 - 0x5E8];
    CC_EnemyShotBase();
};
struct Sub { char p[0x10]; CVector_GAIA_2ND a, b, c; Sub() {} };
class CDarkGaiaSecondBall : public CC_EnemyShotBase {
public:
    s32 e70; s32 e74; char p78[8]; Sub e80;
    s32 ec0; f32 ec4; s32 ec8; f32 ecc; s32 ed0; s32 ed4; char pd8[8];
    f32 ee0; u8 ee4; s32 ee8[2]; char pf0[4]; s32 ef4; u8 ef8; u8 ef9; u8 efa;
    CDarkGaiaSecondBall(s32 a, P* p);
    virtual void a0();
    virtual void b0();
};
CDarkGaiaSecondBall::CDarkGaiaSecondBall(s32 a, P* p) : e70(a), e74(0), ee0(0), ee4(0), ef4(-1), ef8(0), ef9(0), efa(0) {
    func_00109F00(Mgr3(), 1, (B*)this);
    for (u32 i = 0; i < 2; i++) ee8[i] = -1;
    x5E4 = 0;
    x5E0 = (s32)p->a4C;
    func_009853F0(v520, p->v10);
    func_009853F0(v5A0, p->v20);
    func_001FA490(mtx, D_007C2DE0);
    func_001F9E80(mtx, p);
    func_001FA0B0(mtx, v520);
    func_00999A30(&e80, p);
    N::func_009853F0(&e80.a, p->v10);
    N::func_009853F0(&e80.b, p->v20);
    N::func_009853F0(&e80.c, p->v30);
    ec0 = p->a40;
    ec4 = p->a44;
    ec8 = p->a48;
    ecc = p->a4C;
    ed0 = p->a50;
    ed4 = p->a54;
    ee0 = p->a4C;
    func_00279180(this);
}
