#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" char* func_00164070();
extern "C" C_0084A2C0 func_0016FF70(void*);
extern "C" C_0084A2C0 func_0016F6D0(C_0084A2C0*, f32);
extern "C" C_0084A2C0 func_000DB420(void*, C_0084A2C0*);
extern "C" void func_002AB6E0() {
    char* s0 = func_00164070();
    C_0084A2C0 a = func_0016FF70(s0 + 0x20);
    C_0084A2C0 b = func_0016F6D0(&a, *(f32*)(s0 + 0x50));
    func_000DB420(s0 + 0x40, &b);
}
