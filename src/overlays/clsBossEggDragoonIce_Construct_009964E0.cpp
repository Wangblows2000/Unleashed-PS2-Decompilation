#include "common.h"
extern "C" {
extern void* D_00872D88;
extern s8 D_0087440C;
extern u8 D_0099C600[];
extern u8 D_0099D670[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
void func_00109F00(void* m, s32 a, void* b);
void func_00996780(void* s);
}
static inline void* Mgr1() {
    if (!D_00872D88) {
        if (!D_0087440C) {
            CMessageManager_Construct(D_0099C600);
            func_00539F80(D_0099C600, (void*)CMessageManager_Destruct, D_0099D670);
            D_0087440C = 1;
        }
        D_00872D88 = D_0099C600;
    }
    return D_00872D88;
}
class UnkB1_009964E0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
};
class UnkB2_009964E0 {
public:
    char pad[0x28];
    virtual void w0();
};
class CC_EnemyShotBase : public UnkB1_009964E0, public UnkB2_009964E0 {
public:
    CC_EnemyShotBase();
};
struct CC_CVector_49 { char pad[0x30]; CC_CVector_49(); };
class clsBossEggDragoonIce : public CC_EnemyShotBase {
public:
    char p4C[0xE70 - 0x4C]; s32 uE70; char pE74[0xC]; CC_CVector_49 mE80; s32 uEB0; s32 uEB4; s32 uEB8; s32 uEBC;
    s32 uEC0; s32 uEC4; s32 uEC8; s32 uECC; u8 uED0;
    clsBossEggDragoonIce(s32 a);
};
clsBossEggDragoonIce::clsBossEggDragoonIce(s32 a) : uE70(0), uEB0(-1), uEB4(a), uEB8(0), uEC0(0), uEC4(0), uEC8(-1), uECC(-1), uED0(0) {
    func_00109F00(Mgr1(), 1, (UnkB2_009964E0*)this);
    func_00996780(this);
}
