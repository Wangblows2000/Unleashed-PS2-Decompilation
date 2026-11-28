#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" char* func_00164070();
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" char D_007C2DD0[];
extern "C" void func_0037E600(void* s, int a);
extern "C" void func_0037F060(void* s, int a, int b, int c, f32 f);
extern "C" void func_0037EF00(void* s, int a);
extern f32 D_00870468;
extern "C" void func_00386130() {
    char* s = func_00164070();
    *(s32*)(s + 0xB18) = 0;
    func_000DB420(s + 0xA80, D_007C2DD0);
    func_0037E600(s, 0);
    func_0037F060(s, 8, 1, 0, D_00870468);
    *(s32*)(s + 0xA14) = 1;
    func_0037EF00(s, 1);
}
