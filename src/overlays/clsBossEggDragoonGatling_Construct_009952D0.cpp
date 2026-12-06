#include "common.h"
extern "C" {
extern void* D_00872D88;
extern s8 D_0087440C;
extern u8 D_0099C600[];
extern u8 D_0099D620[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
void func_00109F00(void* m, s32 a, void* b);
void func_001FA0A0(void* m);
}
static inline void* Mgr1() {
    if (!D_00872D88) {
        if (!D_0087440C) {
            CMessageManager_Construct(D_0099C600);
            func_00539F80(D_0099C600, (void*)CMessageManager_Destruct, D_0099D620);
            D_0087440C = 1;
        }
        D_00872D88 = D_0099C600;
    }
    return D_00872D88;
}
class UnkB1_009952D0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
};
class UnkB2_009952D0 {
public:
    char pad[0x28];
    virtual void w0();
};
class CC_EnemyShotBase : public UnkB1_009952D0, public UnkB2_009952D0 {
public:
    CC_EnemyShotBase();
};
class clsBossEggDragoonGatling : public CC_EnemyShotBase {
public:
    char p4C[0x4D0 - 0x4C]; u8 u4D0[0xE70 - 0x4D0]; u8 uE70; s32 uE74; s32 uE78; s32 uE7C; s32 uE80; s32 uE84; f32 uE88;
    clsBossEggDragoonGatling(s32 a, f32 f);
};
clsBossEggDragoonGatling::clsBossEggDragoonGatling(s32 a, f32 f) {
    uE70 = 0;
    uE74 = a;
    uE78 = 0;
    uE7C = 0;
    uE80 = -1;
    uE88 = f;
    func_00109F00(Mgr1(), 1, (UnkB2_009952D0*)this);
    func_001FA0A0(u4D0);
    if (0.0f < uE88) uE88 = 0.0f;
}
