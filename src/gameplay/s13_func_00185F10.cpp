#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(char*, char*);
extern "C" void func_00185F10(char* self, char* a, char* b, f32 f) {
    func_000DB420(self + 0x2B0, a);
    func_000DB420(self + 0x2A0, b);
    *(f32*)(self + 0x2C0) = f;
}
