#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_0016F6E0(f32, void*);
extern "C" void func_000ED300(void*, C_0084A2C0*, C_0084A2C0*);
extern "C" int func_001F9510(void* self, void* b, void* c, f32 t) {
    C_0084A2C0 o1 = func_0016F6E0(1.0f - t, b);
    C_0084A2C0 o2 = func_0016F6E0(t, c);
    func_000ED300(self, &o1, &o2);
    return 0;
}
