#include "common.h"
extern "C" void func_001F9760(void* p, int a);
extern "C" int func_002D6400(void* p, int n);
extern "C" int func_00539940(int a, int b, void* c, void* d, int e);
extern "C" void func_004C2480(int a, void* p);
extern "C" char D_007BDF08[];
extern "C" char D_007BDEE8[];
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} C_0084A2C0(int a) { func_001F9760(this, a); } };
extern "C" void func_001E83B0(char* self, int a) {
    int s0 = func_002D6400(self + 0x3FC, 0xB);
    C_0084A2C0 o(a);
    func_004C2480(func_00539940(s0, 0x1C, D_007BDF08, D_007BDEE8, 0), &o);
}
