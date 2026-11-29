#include "common.h"
class CC_001FE7A0 { public: char pad[16]; CC_001FE7A0(int a, int b); };
class CC_001FE6E0 { public: char pad[16]; CC_001FE6E0(); };
class W { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int a); };
extern "C" W* func_001090D0(void* t, int i);
extern "C" int func_001FEE70(const CC_001FE7A0& a, const CC_001FE6E0& b);
extern "C" void func_003D83D0(void* a, f32 b);
extern "C" void func_00431640(void* t);
extern "C" void func_004312F0(char* t, f32 d) {
    f32 r = *(f32*)(t + 0x230) - d;
    *(f32*)(t + 0x230) = r;
    if (r < 0.0f) {
        *(f32*)(t + 0x230) = 0.0f;
        W* o = func_001090D0(t, 0);
        o->v3(func_001FEE70(CC_001FE7A0(0xB, 8), CC_001FE6E0()));
        o = func_001090D0(t, 1);
        o->v3(func_001FEE70(CC_001FE7A0(0xB, 8), CC_001FE6E0()));
        *(u8*)(t + 0x22C) = 0;
        *(u8*)(t + 0x22D) = 0;
    }
    func_003D83D0(t + 0x204, *(f32*)(t + 0x230));
    func_00431640(t);
}
