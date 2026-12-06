#include "common.h"
extern "C" {
extern void* D_00872D88;
extern s8 D_0087440C;
extern u8 D_0099C600[];
extern u8 D_0099D6C0[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
void func_00109F00(void* m, s32 a, void* b);
void func_001FA0A0(void* m);
void func_001FA0B0(void* m, const void* v);
s32 func_00680488();
}
static inline void* Mgr1() {
    if (!D_00872D88) {
        if (!D_0087440C) {
            CMessageManager_Construct(D_0099C600);
            func_00539F80(D_0099C600, (void*)CMessageManager_Destruct, D_0099D6C0);
            D_0087440C = 1;
        }
        D_00872D88 = D_0099C600;
    }
    return D_00872D88;
}
class UnkB1_00997490 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
};
class UnkB2_00997490 {
public:
    char pad[0x28];
    virtual void w0();
};
class CC_EnemyShotBase : public UnkB1_00997490, public UnkB2_00997490 {
public:
    CC_EnemyShotBase();
};
struct CVector_DRAGOON { f32 x, y, z; CVector_DRAGOON() {} virtual ~CVector_DRAGOON() {} };
struct E { u8 p[0xCF4]; f32 uCF4; };
extern "C" f32 D_0099BC58[];
extern "C" CVector_DRAGOON func_009858F0(const CVector_DRAGOON&, const CVector_DRAGOON&);
extern "C" CVector_DRAGOON func_00985890(const CVector_DRAGOON&, const CVector_DRAGOON&);
extern "C" CVector_DRAGOON func_00994FF0(E*);
class clsBossEggDragoonIceWall : public CC_EnemyShotBase {
public:
    char p4C[0x4D0 - 0x4C]; u8 u4D0[0x50]; u8 u520b[0x10]; u8 p530[0xE70 - 0x530];
    u8 uE70; E* uE74; s32 uE78; s32 uE7C; f32 uE80; s32 uE84; s32 uE88; f32 uE8C; s32 uE90; s32 uE94;
    CVector_DRAGOON& u520() { return *(CVector_DRAGOON*)u520b; }
    clsBossEggDragoonIceWall(E* e, s32 i, const CVector_DRAGOON& p, const CVector_DRAGOON& d);
};
clsBossEggDragoonIceWall::clsBossEggDragoonIceWall(E* e, s32 i, const CVector_DRAGOON& p, const CVector_DRAGOON& d)
    : uE70(0), uE74(e), uE78(0), uE7C(0), uE90(1) {
    func_00109F00(Mgr1(), 1, (UnkB2_00997490*)this);
    func_00985890(u520(), func_009858F0(p, d));
    u520().y = func_00994FF0(e).y;
    func_001FA0A0(u4D0);
    func_001FA0B0(u4D0, u520b);
    uE80 = 0.1f * (f32)i * D_0099BC58[0];
    uE8C = uE80 + uE74->uCF4;
    uE88 = 0;
    uE94 = func_00680488() % 2;
}
