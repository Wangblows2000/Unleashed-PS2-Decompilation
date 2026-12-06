#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" char D_00898630[];
extern "C" f32 D_0087391C;
extern "C" CVector func_000DB420(void*, void*);
extern "C" void func_004C9820(char* s) {
    func_000DB420(D_00898630, s);
    D_0087391C = -*(f32*)(s + 8);
}
