#include "common.h"
extern "C" void* func_000D6BE0(u32);
extern "C" void* func_000D6BD0(u32);
extern "C" void func_000E5580(void*, s32);
inline void* operator new[](unsigned int n) { return func_000D6BE0(n); }
struct E16 { s32 a, b, c, d; };
struct A3 { s32 v[3]; A3() { s32* p = v; for (u32 i = 0; i < 3; i++) p[i] = 0; } };
class CC_000E4520 { public: char pad[0x1C]; CC_000E4520(); };
class CC_00222DC0 { public: char pad[0x10]; CC_00222DC0(); };
class CC_000D2930 { public: char pad[0x2C]; CC_000D2930(); };
class CC_00216C70 { public: char pad[0x18]; CC_00216C70(); };
class CC_003457F0 {
public:
    char pad[0xD0];
    CC_003457F0(void* o);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct G { CC_00216C70 a; A3 b; A3 c; };
class C_00859900 : public CC_000E4520 {
public:
    virtual void v0();
    CC_00222DC0 m20;
    CC_000D2930 m30;
    CC_000D2930 m5C;
    s32 f88; u8 f8C; char p8D[7]; s32 f94; E16* f98; s32 f9C; u8 fA0; char pA1[3];
    G g1; G g2;
    CC_003457F0* f104; s32 f108; s32 f10C; u8 f110;
    C_00859900();
};
C_00859900::C_00859900() {
    f104 = 0;
    func_000E5580(this, 2);
    f88 = 0;
    f8C = 0;
    f94 = 1;
    f98 = new E16[f94];
    s32 j = 0;
    goto test;
body:
    f98[j].a = -1;
    f98[j].b = 0;
    f98[j].c = 0;
    f98[j].d = 0;
    j++;
test:
    if (j < f94) goto body;
    f9C = 0;
    fA0 = 0;
    f104 = new CC_003457F0(this);
    f108 = 0;
    f10C = 0;
    f110 = 0;
}
