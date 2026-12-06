#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(void*, void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_0016EC70(char* self, char* a) {
    *(f32*)(self + 0x70) = *(f32*)(a + 0);
    *(f32*)(self + 0x74) = *(f32*)(a + 4);
    *(f32*)(self + 0x78) = *(f32*)(a + 8);
    *(f32*)(self + 0x7C) = *(f32*)(a + 0xC);
    func_000DB420(self + 0x80, a + 0x10);
    func_001FA490(self + 0x90, a + 0x20);
}
