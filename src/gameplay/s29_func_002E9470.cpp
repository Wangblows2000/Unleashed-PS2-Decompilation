#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(void*, int);
extern "C" void func_002E9470(char* p, int a, int b, f32 f) {
    func_000DB420(p, a);
    func_000DB420(p + 0x10, b);
    *(f32*)(p + 0x20) = f;
}
