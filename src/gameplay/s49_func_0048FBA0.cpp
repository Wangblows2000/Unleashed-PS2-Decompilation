#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct V { char b[0x40]; };
extern "C" char D_007C2DE0[];
extern "C" void func_001FA490(char*, ...);
extern "C" V func_001FA500(char*, char*);
extern "C" C_0084A2C0 func_001F9D00(V);
extern "C" void func_001F9D70(char*, C_0084A2C0);
extern "C" void func_0023B040(char*, int, char*);
extern "C" void func_0048FBA0(char* self) {
    char t[0x40];
    func_001FA490(self + 0x220);
    func_001FA490(t, D_007C2DE0);
    func_001F9D70(t, func_001F9D00(func_001FA500(self + 0x1E0, self + 0x220)));
    func_0023B040(self, *(int*)(self + 0x260), t);
}
