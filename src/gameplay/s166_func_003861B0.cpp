#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct S { char p[0xA34]; s32 fA34; char p2[0xCA4 - 0xA38]; s32 fCA4; };
extern "C" char D_007C2DD0[];
extern "C" S* func_00164070();
extern "C" C_0084A2C0 func_000DB420(void* a, void* b);
extern "C" void func_003861B0() {
    S* s = func_00164070();
    func_000DB420((char*)s + 0xA80, D_007C2DD0);
    if (s->fCA4 == 3) s->fA34 = 1;
    else s->fA34 = 0;
}
