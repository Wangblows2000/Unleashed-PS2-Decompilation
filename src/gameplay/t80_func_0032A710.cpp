#include "common.h"
extern "C" void func_00517E30(void* d, const void* s);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(const void* p) { func_00517E30(this, p); } virtual ~C_0084A2C0() {} };
class CC_001FA490 { public: f32 m[16]; CC_001FA490(const CC_001FA490& o); };
extern "C" char* D_00872F48;
extern "C" C_0084A2C0 func_001FA590(const CC_001FA490& m, const C_0084A2C0& v);
extern "C" C_0084A2C0 func_001FA620(const CC_001FA490& m, const C_0084A2C0& v);
extern "C" C_0084A2C0 func_000DB420(void* a, const C_0084A2C0& b);
extern "C" void func_0032A710(char* s) {
    CC_001FA490 m(*(CC_001FA490*)(D_00872F48 + 0x120));
    func_000DB420(s + 0x90, func_001FA590(m, C_0084A2C0(s + 0x64)));
    func_000DB420(s + 0xA0, func_001FA620(m, C_0084A2C0(s + 0x70)));
    func_000DB420(s + 0xB0, func_001FA590(m, C_0084A2C0(s + 0x7C)));
}
