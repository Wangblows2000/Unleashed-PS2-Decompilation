#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" char* func_00164070();
extern "C" C_0084A2C0 func_0016F6D0(void* a, f32 s);
extern "C" C_0084A2C0 func_000DB420(void* a, const C_0084A2C0& b);
extern "C" void func_002AB3B0() {
    char* v = func_00164070();
    func_000DB420(v + 0x40, func_0016F6D0(v + 0x20, *(f32*)(v + 0x50)));
}
