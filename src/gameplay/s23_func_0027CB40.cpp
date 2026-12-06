#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(void*, int);
extern "C" void func_0027CB40(char* self, int a1, int a2, int a3) {
    if (*(int*)(self + 0x4C)) {
        *(int*)(self + 0x4C) = 2;
        func_000DB420(self + 0x60, a1);
        func_000DB420(self + 0x70, a3);
    }
}
