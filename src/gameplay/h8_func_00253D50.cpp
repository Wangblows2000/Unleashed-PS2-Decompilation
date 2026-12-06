#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(int, int);
extern "C" void func_00253D50(u32* self, int a1) {
    *self = *self | 0x10;
    func_000DB420((int)((char*)self + 0x50), a1);
}
