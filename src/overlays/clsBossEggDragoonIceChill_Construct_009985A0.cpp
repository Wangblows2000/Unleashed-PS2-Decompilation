#include "common.h"
extern "C" {
extern void* D_00872D88;
extern s8 D_0087440C;
extern u8 D_0099C600[];
extern u8 D_0099D710[];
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
            func_00539F80(D_0099C600, (void*)CMessageManager_Destruct, D_0099D710);
            D_0087440C = 1;
        }
        D_00872D88 = D_0099C600;
    }
    return D_00872D88;
}
class UnkB1_009985A0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
};
class UnkB2_009985A0 {
public:
    char pad[0x28];
    virtual void w0();
};
class CC_EnemyShotBase : public UnkB1_009985A0, public UnkB2_009985A0 {
public:
    CC_EnemyShotBase();
};
struct CVector_DRAGOON {
    f32 x, y, z;
    CVector_DRAGOON() {}
    CVector_DRAGOON(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_DRAGOON() {}
};
struct E { u8 p[0xBA4]; f32 uBA4; };
extern "C" CVector_DRAGOON func_00985890(const CVector_DRAGOON&, const CVector_DRAGOON&);
class clsBossEggDragoonIceChill : public CC_EnemyShotBase {
public:
    char p4C[0x4D0 - 0x4C]; u8 u4D0[0x50]; u8 u520b[0x10]; u8 p530[0xE70 - 0x530];
    u8 uE70; E* uE74; s32 uE78; s32 uE7C; s32 uE80; s32 uE84; s32 uE88; s32 uE8C;
    CVector_DRAGOON& u520() { return *(CVector_DRAGOON*)u520b; }
    clsBossEggDragoonIceChill(E* e, const CVector_DRAGOON& p);
};
clsBossEggDragoonIceChill::clsBossEggDragoonIceChill(E* e, const CVector_DRAGOON& p)
    : uE70(0), uE74(e), uE78(-1), uE7C(0), uE80(0), uE84(-1), uE8C(0) {
    func_00109F00(Mgr1(), 1, (UnkB2_009985A0*)this);
    func_00985890(u520(), CVector_DRAGOON(p.x, e->uBA4 - 0.1f, p.z));
    func_001FA0A0(u4D0);
    func_001FA0B0(u4D0, u520b);
}
