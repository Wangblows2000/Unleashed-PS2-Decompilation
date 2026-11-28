#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(C_0084A2C0*);
extern "C" void func_00238560(void*, C_0084A2C0*, f32);
extern "C" void func_001F9760(void*, C_0084A2C0*);
extern "C" int func_003F2720(char* a, void* b, f32 f) {
    C_0084A2C0 l;
    func_001F94C0(&l);
    func_00238560(b, &l, f);
    *(void**)(a + 0xC) = D_0084A2C0;
    func_001F9760(a, &l);
    return 0;
}
