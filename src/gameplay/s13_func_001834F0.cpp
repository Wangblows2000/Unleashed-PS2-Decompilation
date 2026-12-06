#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" int func_001856C0(void*, int);
extern "C" CVector func_0016F6D0(int, f32);
extern "C" void func_00183560(void*, CVector*);
extern "C" void func_001834F0(void* self, int a, f32 f) {
    if (!func_001856C0(self, 7)) {
        CVector t = func_0016F6D0(a, f);
        func_00183560(self, &t);
    }
}
