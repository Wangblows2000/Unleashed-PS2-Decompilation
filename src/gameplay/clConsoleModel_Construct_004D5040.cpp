#include "common.h"
class CC_TObject { public: char pad[0x1C]; virtual void v0() {} CC_TObject(); };
struct CC_DisplayerBase_2 { char pad[0x2C]; CC_DisplayerBase_2(); };
struct CC_NNMotionObject { char pad[0x140]; CC_NNMotionObject(); };
struct CC_NNOptMotionObject { char pad[0x150]; CC_NNOptMotionObject(); };
struct CC_NNTexList { char pad[0x18]; CC_NNTexList(); };
struct CC_0020EDC0 { char pad[0x18]; CC_0020EDC0(); };
struct CC_CVector_58 { char pad[0xE8]; CC_CVector_58(); };
extern "C" void func_001F94C0(void*);
class CVector { public: char pad[0xC]; virtual void v0(); CVector() { func_001F94C0(this); } };
extern "C" void func_004D6AA0(void*);
extern "C" void func_004D5130(void*);
class clConsoleModel : public CC_TObject {
public:
    CC_DisplayerBase_2 m20, m4C, m78;
    char g[0xC];
    CC_NNMotionObject mB0;
    CC_NNOptMotionObject m1F0;
    CC_NNTexList m340;
    CC_0020EDC0 m358;
    CC_CVector_58 m370;
    s32 f458, f45C, f460;
    char g2[0x6C];
    CVector v4D0;
    CVector v4E0;
    char g3[0x10];
    CVector v500;
    char g4[0x40];
    s32 arr[3];
    char tail[4];
    clConsoleModel();
    virtual void vv0();
};
clConsoleModel::clConsoleModel() : f458(0), f45C(0), f460(0) {
    s32* a = arr;
    for (u32 i = 0; i < 3; i++) a[i] = 0;
    func_004D6AA0(tail);
    func_004D5130(this);
}
