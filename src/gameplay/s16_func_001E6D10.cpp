#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(void* p, int v);
extern "C" void func_001E6D10(char* self, int a, int b, int c, f32 f) {
    *(f32*)(self + 0x11F4) = f;
    func_000DB420(self + 0x1200, a);
    func_000DB420(self + 0x1210, b);
    func_000DB420(self + 0x1220, c);
}
