#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001835D0(void*);
extern "C" f32 func_001F9300(void*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016F6E0(f32, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000ED2F0(void*, const C_0084A2C0&);
extern "C" f32 func_0018AE20(void*);
extern "C" void func_0018AC00(void*, const C_0084A2C0&, f32);
extern "C" void func_0018AB60(char* self) {
    C_0084A2C0 t3 = func_0016F6E0(func_001F9300(self + 0x640, func_001835D0(self)), func_001835D0(self));
    C_0084A2C0 t4 = func_000ED2F0(self + 0x640, t3);
    func_0018AC00(self, t4, func_0018AE20(self));
}
