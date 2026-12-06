#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void* s);
extern "C" CVector func_000DB420(int a, const CVector& b);
struct Out { char pad[0x10]; int k; f32* pf; int* pi; };
extern "C" int func_0041E1E0(char* self, Out* o) {
    func_000DB420(o->k, func_001F9D00(self + 0xC0));
    *o->pf = *(f32*)(self + 0x1A8);
    *o->pi = *(int*)(self + 0x198);
    return 1;
}
