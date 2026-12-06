#include "common.h"
extern "C" void* func_000D6BE0(u32);
extern "C" void* func_000D6BD0(u32);
extern "C" void func_000E5580(void*, s32);
inline void* operator new[](unsigned int n) { return func_000D6BE0(n); }
struct E16 { s32 a, b, c, d; };
struct A3 { s32 v[3]; A3() { s32* p = v; for (u32 i = 0; i < 3; i++) p[i] = 0; } };
class CC_TObject { public: char pad[0x1C]; CC_TObject(); };
class CC_00222DC0 { public: char pad[0x10]; CC_00222DC0(); };
class CC_DisplayerBase_2 { public: char pad[0x2C]; CC_DisplayerBase_2(); };
class CC_00216C70 { public: char pad[0x18]; CC_00216C70(); };
class CC_003457F0 {
public:
    char pad[0xD0];
    CC_003457F0(void* o);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct G { CC_00216C70 a; A3 b; A3 c; };
class TItemGet : public CC_TObject {
public:
    virtual void v0();
    CC_00222DC0 m20;
    CC_DisplayerBase_2 m30;
    CC_DisplayerBase_2 m5C;
    s32 f88; u8 f8C; char p8D[7]; s32 f94; E16* f98; s32 f9C; u8 fA0; char pA1[3];
    G g1; G g2;
    CC_003457F0* f104; s32 f108; s32 f10C; u8 f110;
    TItemGet();
};
TItemGet::TItemGet() {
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
