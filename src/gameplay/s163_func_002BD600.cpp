#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct E16 { char b[16]; };
extern "C" int D_0087325C;
extern "C" E16 D_00885630[];
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" void func_002BD600(void* p) {
    if (D_0087325C < 0x40) {
        func_000DB420(&D_00885630[D_0087325C], p);
        D_0087325C++;
    }
}
