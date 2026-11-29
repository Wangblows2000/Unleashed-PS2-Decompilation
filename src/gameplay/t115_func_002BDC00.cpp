#include "common.h"
extern "C" void func_001F94C0(void* v);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct V4 { f32 x, y, z, w; };
class CC_001FE690 { public: char pad[16]; CC_001FE690(); };
class CC_001FE9D0 { public: char pad[16]; CC_001FE9D0(int a, int b); };
class CC_002BD0A0 { public: char pad[0x128]; CC_002BD0A0(); };
extern "C" C_0084A2C0 D_007C2DD0;
extern "C" V4 D_007C2DB0;
extern "C" C_0084A2C0 func_000DB420(void* a, const C_0084A2C0& b);
extern "C" void func_002BD1C0(void* p, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, const C_0084A2C0& v);
extern "C" void* func_001FEE70(const CC_001FE690& a, const CC_001FE9D0& b);
extern "C" void func_002BD5D0(void* p, void* q);
class C_00852BD0 : public CC_002BD0A0 {
public:
    virtual void v0();
    char pad12C[4];
    C_0084A2C0 m130;
    V4 m140;
    C_0084A2C0 m150, m160, m170, m180, m190, m1A0;
    s32 m1B0, m1B4, m1B8, m1BC;
    C_00852BD0();
};
C_00852BD0::C_00852BD0() {
    func_000DB420(&m130, D_007C2DD0);
    m140 = D_007C2DB0;
    func_000DB420(&m150, D_007C2DD0);
    func_000DB420(&m160, D_007C2DD0);
    func_000DB420(&m170, D_007C2DD0);
    func_000DB420(&m180, D_007C2DD0);
    m1B0 = 0;
    m1BC = 0;
    m1B4 = 1;
    m1B8 = 0;
    C_0084A2C0 z(0.0f, 0.0f, 0.0f);
    func_002BD1C0(this, 5.0f, -0.1f, 1.8f, 5.0f, -0.1f, 5.0f, 5.0f, z);
    func_002BD5D0(this, func_001FEE70(CC_001FE690(), CC_001FE9D0(0x29, 0x2A)));
}
