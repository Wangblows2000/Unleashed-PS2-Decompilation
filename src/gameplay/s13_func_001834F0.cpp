#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" int func_001856C0(void*, int);
extern "C" C_0084A2C0 func_0016F6D0(int, f32);
extern "C" void func_00183560(void*, C_0084A2C0*);
extern "C" void func_001834F0(void* self, int a, f32 f) {
    if (!func_001856C0(self, 7)) {
        C_0084A2C0 t = func_0016F6D0(a, f);
        func_00183560(self, &t);
    }
}
