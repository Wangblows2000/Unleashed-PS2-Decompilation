#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const void* p);
    virtual ~C_0084A2C0() {}
};
struct Q_004A5D20 { f32 v[4]; };
extern "C" void func_001FA490(void*, const void*);
struct M_004A5D20;
extern "C" void func_005182E0(M_004A5D20*, void*);
struct M_004A5D20 {
    u8 b[0x40];
    M_004A5D20() {}
    M_004A5D20(void* p) { func_005182E0(this, p); }
};
static inline void Set_004A5D20(M_004A5D20* d, const M_004A5D20& o) { func_001FA490(d, &o); }
struct R_004A5D20 { char pad[0x50]; s32 f50; };
struct S_004A5D20 {
    char p0[0x4D0];
    u8 u4D0[0xC4];
    void* u594;
    void* u598;
    char p1[0x840 - 0x59C];
    u8 u840[0x9D4 - 0x840];
    u8 u9D4[0xC];
    u8 u9E0[0xAB0 - 0x9E0];
    M_004A5D20 uAB0;
};
extern "C" {
extern void* D_00872CE8;
extern u8 D_007C2DE0[];
void* func_001F7C90(s32, s32);
void func_004A60F0(S_004A5D20*, void*);
void func_004A6180(S_004A5D20*, void*);
void EnmDarkGaiaFlyingHand_RegisterStates(S_004A5D20*);
void func_001F7BD0(S_004A5D20*, s32, s32);
void func_001F80F0(S_004A5D20*, const C_0084A2C0&);
void func_00517E30(C_0084A2C0*, const void*);
void func_001FA0B0(void*, const C_0084A2C0&);
void func_001F9E80(void*, const Q_004A5D20&);
R_004A5D20* func_001F8060(S_004A5D20*);
void* func_000F01E0(void*, s32);
}
inline C_0084A2C0::C_0084A2C0(const void* p) { func_00517E30(this, p); }
extern "C" C_0084A2C0 func_001F9D00(const void*);
extern "C" Q_004A5D20 func_00516E40(const void*);
extern "C" M_004A5D20 func_001FA500(const M_004A5D20&, const M_004A5D20&);

extern "C" void EnmDarkGaiaFlyingHand_vfunc02(S_004A5D20* s) {
    void* h = func_001F7C90(1, 0x34);
    func_004A60F0(s, h);
    func_004A6180(s, h);
    EnmDarkGaiaFlyingHand_RegisterStates(s);
    func_001F7BD0(s, 4, 0x010003E8);
    func_001F80F0(s, func_001F9D00(s->u4D0));
    s->u594 = s->u840;
    s->u598 = s->u840;
    func_001FA490(&s->uAB0, D_007C2DE0);
    func_001FA0B0(&s->uAB0, C_0084A2C0(s->u9D4));
    func_001F9E80(&s->uAB0, func_00516E40(s->u9E0));
    R_004A5D20* r = func_001F8060(s);
    void* d = D_00872CE8;
    M_004A5D20 a(func_000F01E0(d, *(volatile s32*)&r->f50));
    Set_004A5D20(&s->uAB0, func_001FA500(a, s->uAB0));
}
/* EnmDarkGaiaFlyingHand_vfunc02 was func_004A5D20 (address 0x004A5D20); evidence: analysis/naming/names.csv */
