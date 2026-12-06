#include "common.h"
class CC_000E4520 { public: char pad[0x1C]; virtual void v0() {} CC_000E4520(); };
struct CC_000D2930 { char pad[0x2C]; CC_000D2930(); };
struct CC_000DACB0 { char pad[0x140]; CC_000DACB0(); };
struct CC_0039BCD0 { char pad[0x150]; CC_0039BCD0(); };
struct CC_000DA100 { char pad[0x18]; CC_000DA100(); };
struct CC_0020EDC0 { char pad[0x18]; CC_0020EDC0(); };
struct CC_003517C0 { char pad[0xE8]; CC_003517C0(); };
extern "C" void func_001F94C0(void*);
class CVector { public: char pad[0xC]; virtual void v0(); CVector() { func_001F94C0(this); } };
extern "C" void func_004D6AA0(void*);
extern "C" void func_004D5130(void*);
class clConsoleModel : public CC_000E4520 {
public:
    CC_000D2930 m20, m4C, m78;
    char g[0xC];
    CC_000DACB0 mB0;
    CC_0039BCD0 m1F0;
    CC_000DA100 m340;
    CC_0020EDC0 m358;
    CC_003517C0 m370;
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
