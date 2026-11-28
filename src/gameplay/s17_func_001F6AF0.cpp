#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" int func_00170A40();
extern "C" C_0084A2C0 func_00183720(int);
extern "C" void func_00183320(int, void*);
extern "C" void func_001F6AF0(u8* self) {
    int s = func_00170A40();
    if (!self[0x5C]) {
        C_0084A2C0 t = func_00183720(s);
        func_00183320(s, self + 0x60);
        self[0x5C] = 1;
    }
}
