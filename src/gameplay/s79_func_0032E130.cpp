#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void func_003D7DF0(void*, void*, void*, void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
extern "C" char D_007D4C18[];
extern "C" void func_0032E130(char* s) {
    char buf[0x40];
    func_003D7DF0(s + 0x1B4, D_007D4C18, buf, 0);
    func_000DB420(s + 0x200, func_001F9D00(buf));
    func_003D7DF0(s + 0x1B4, D_007D4C18, buf, s + 0xC0);
    func_000DB420(s + 0x210, func_001F9D00(buf));
    s[0x220] = 0;
}
