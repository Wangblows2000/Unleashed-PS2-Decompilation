#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void* func_00164070(void* a);
extern "C" s32 func_00182E40(void* a);
extern "C" C_0084A2C0 func_000DB420(void* a, C_0084A2C0 b);
extern "C" C_0084A2C0 func_001F9C90(s32 a);
extern "C" C_0084A2C0 func_001F9C80(s32 a);
extern "C" C_0084A2C0 func_001F9CF0(s32 a);
extern "C" void func_001B8940(void* self, void* a1, void* a2, void* a3) {
    func_00164070(self);
    s32 r = func_00182E40(func_00164070(self));
    func_000DB420(a2, func_001F9C90(r));
    func_000DB420(a3, func_001F9C80(r));
    func_000DB420(a1, func_001F9CF0(r));
}
