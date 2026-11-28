#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void* s);
extern "C" C_0084A2C0 func_000DB420(int a, const C_0084A2C0& b);
struct Out { char pad[0x10]; int k; f32* pf; int* pi; };
extern "C" int func_0041E1E0(char* self, Out* o) {
    func_000DB420(o->k, func_001F9D00(self + 0xC0));
    *o->pf = *(f32*)(self + 0x1A8);
    *o->pi = *(int*)(self + 0x198);
    return 1;
}
