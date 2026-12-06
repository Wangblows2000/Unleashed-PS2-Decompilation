#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(void* a, s32 b);
extern "C" void func_00253880(char* s, s32 a) {
    for (s32 i = 0; i < 16; i++) {
        func_000DB420(s + i * 16 + 0x10, a);
    }
    func_000DB420(s + 0x110, a);
}
