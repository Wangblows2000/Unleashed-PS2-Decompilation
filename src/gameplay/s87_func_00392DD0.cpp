#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void* func_00164070();
extern "C" void func_00185AB0(void* a, f32 f);
extern "C" C_0084A2C0 func_0016E680(void* a);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0& a);
extern "C" C_0084A2C0 func_0016F6D0(f32 f, const C_0084A2C0& a);
extern "C" void func_001832D0(void* a, const C_0084A2C0& b);
extern "C" void func_001E3FE0(void* a);
extern "C" void func_0016E2C0(void* a, int n);
extern "C" void func_00183660(void* a);
extern "C" void func_00392DD0(int* self) {
    void* s0 = func_00164070();
    func_00185AB0(s0, -1.0f);
    func_001832D0(s0, func_0016F6D0(5.0f, func_001F93C0(func_0016E680(s0))));
    func_001E3FE0(s0);
    func_0016E2C0(s0, 0x43);
    func_00183660(s0);
    self[0x68 / 4] = 0;
}
