#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" int func_00168CE0(int);
extern "C" int func_00182E40(int);
extern "C" C_0084A2C0 func_001F9C90(int);
extern "C" C_0084A2C0 func_001F9C80(int);
extern "C" C_0084A2C0 func_001F9CF0(int);
extern "C" C_0084A2C0 func_000DB420(int, C_0084A2C0);
extern "C" void func_00482E80(int a0, int a1, int a2, int a3) {
    int s0 = func_00182E40(func_00168CE0(a0));
    func_000DB420(a2, func_001F9C90(s0));
    func_000DB420(a3, func_001F9C80(s0));
    func_000DB420(a1, func_001F9CF0(s0));
}
