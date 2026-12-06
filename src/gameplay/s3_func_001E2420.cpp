#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" char D_007C2DD0[];
extern "C" CVector func_000DB420(void*, void*);
extern "C" void func_001E2420(char* s) {
    *(int*)(s + 0xF90) = 0;
    func_000DB420(s + 0xFA0, D_007C2DD0);
    *(int*)(s + 0xFB0) = 0;
    *(int*)(s + 0xFB4) = 0;
}
