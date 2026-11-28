#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_0016E680(void*);
extern "C" void func_001DF480(void*, C_0084A2C0&, void*, void*);
extern "C" void func_001E05F0(char* a) {
    C_0084A2C0 t = func_0016E680(a);
    func_001DF480(a, t, a + 0xDB0, a + 0x1030);
}
