#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" char* func_00164070();
extern "C" CVector func_0016FF70(void*);
extern "C" CVector func_0016F6D0(CVector*, f32);
extern "C" CVector func_000DB420(void*, CVector*);
extern "C" void func_002AB6E0() {
    char* s0 = func_00164070();
    CVector a = func_0016FF70(s0 + 0x20);
    CVector b = func_0016F6D0(&a, *(f32*)(s0 + 0x50));
    func_000DB420(s0 + 0x40, &b);
}
