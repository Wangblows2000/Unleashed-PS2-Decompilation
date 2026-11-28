#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_0016DE60();
extern "C" C_0084A2C0 func_0016E6F0(void*);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" void func_000ED300(void*, const C_0084A2C0&, const C_0084A2C0&);
extern "C" s32 func_001D7570(void* self, void* p) {
    C_0084A2C0 a = func_0016DE60();
    C_0084A2C0 b = func_0016E6F0(p);
    C_0084A2C0 c = func_001F93C0(b);
    C_0084A2C0 d = func_0016F6D0(c, 0.5f);
    func_000ED300(self, a, d);
    return 0;
}
