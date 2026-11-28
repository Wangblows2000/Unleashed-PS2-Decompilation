#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" char D_007F6E20[];
extern "C" void func_003D7DF0(void* a, void* b, void* c, void* d);
extern "C" int func_001090D0(void* s, int a);
extern "C" void func_002152F0(int a, void* b);
extern "C" C_0084A2C0 func_00409620(int i);
extern "C" void func_001FA0B0(void* a, const C_0084A2C0& b);
extern "C" int func_00109540(void* s, int a);
extern "C" void func_001FE260(int a, void* b);
extern "C" void func_00409E40(char* self) {
    char buf[0x40];
    func_003D7DF0(self + 0x1AC, D_007F6E20, buf, self + 0xC0);
    func_002152F0(func_001090D0(self, 0), buf);
    func_001FA0B0(buf, func_00409620(*(int*)(self + 0x19C)));
    func_001FE260(func_00109540(self, 0), buf);
}
