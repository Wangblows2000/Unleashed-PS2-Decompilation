#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void* func_00168CE0();
extern "C" C_0084A2C0 func_00183720(void* p);
extern "C" void func_00183320(void* a, void* b);
extern "C" void func_00483B30(u8* t) {
    void* s = func_00168CE0();
    if (!t[0x14]) {
        C_0084A2C0 tmp = func_00183720(s);
        func_00183320(s, t + 0x20);
        t[0x14] = 1;
    }
}
