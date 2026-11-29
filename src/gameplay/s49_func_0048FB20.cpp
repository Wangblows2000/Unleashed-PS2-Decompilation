#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(char*, int);
extern "C" void func_0048FBA0(char*);
extern "C" void func_0023AF90(char*, int, int);
extern "C" void func_0048FB20(char* self, int a1, int a2, int a3, f32 f) {
    func_0048FBA0(self);
    func_000DB420(self + 0x270, a2);
    *(f32*)(self + 0x280) = f;
    *(int*)(self + 0x1A8) = a3;
    func_0023AF90(self, *(int*)(self + 0x260), 1);
}
