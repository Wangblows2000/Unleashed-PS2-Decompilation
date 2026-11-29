#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void* p, int x);
struct S { char pad[0xC]; int st; char pad2[0x20-0x10]; };
extern "C" void func_00279C30(S* s, int x) {
    if (s->st) {
        s->st = 2;
        func_000DB420((char*)s + 0x20, x);
    }
}
