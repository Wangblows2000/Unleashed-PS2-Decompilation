#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void func_001F94C0(C_0084A2C0*);
extern "C" void func_00517F30(C_0084A2C0*, int);
extern "C" void func_001F9760(char*, C_0084A2C0*);
extern "C" int func_001F93C0(char* self, int a) {
    C_0084A2C0 o;
    func_001F94C0(&o);
    func_00517F30(&o, a);
    extern u8 D_0084A2C0[]; *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &o);
    return 0;
}
