#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" char* func_00164070();
extern "C" CVector func_0016F6D0(void* a, f32 s);
extern "C" CVector func_000DB420(void* a, const CVector& b);
extern "C" void func_002AB3B0() {
    char* v = func_00164070();
    func_000DB420(v + 0x40, func_0016F6D0(v + 0x20, *(f32*)(v + 0x50)));
}
