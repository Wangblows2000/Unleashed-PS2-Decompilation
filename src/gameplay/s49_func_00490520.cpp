#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void func_001FA490(char*, char*);
extern "C" C_0084A2C0 func_001F9D00(char*);
extern "C" int func_002C5D30(int, C_0084A2C0*, int, int, f32);
extern "C" int func_00490520(char* self, int a1) {
    char t[0x40];
    if (a1 == -1) return -1;
    func_001FA490(t, *(char**)(*(char**)(self + 0x10)) + 0x1E0);
    C_0084A2C0 u = func_001F9D00(t);
    return func_002C5D30(a1, &u, 0, 0, 0.0f);
}