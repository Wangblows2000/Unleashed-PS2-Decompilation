#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void func_001F9760(C_0084A2C0*, void*);
extern "C" f32 func_001F94F0(C_0084A2C0*, int);
extern "C" u8 func_002AEBD0(char* p, int a1, f32 t) {
    C_0084A2C0 loc;
    func_001F9760(&loc, p + 0x60);
    f32 d = func_001F94F0(&loc, a1);
    if (0.0f == t) t = *(f32*)(p + 0x110);
    return d <= t;
}
