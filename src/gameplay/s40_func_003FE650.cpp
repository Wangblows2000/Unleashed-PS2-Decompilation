#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, void*);
extern "C" C_0084A2C0 func_000DB420(int, const C_0084A2C0&);
extern "C" int func_003FE650(char* s, char* t) {
    C_0084A2C0 a = func_001F9D00(s + 0xC0);
    C_0084A2C0 b = func_000ED300(a, s + 0x240);
    func_000DB420(*(int*)(t + 0x10), b);
    return 1;
}
