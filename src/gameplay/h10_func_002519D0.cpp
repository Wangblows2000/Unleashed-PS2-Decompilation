#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(int);
extern "C" void func_002519D0(u8* self, s32 v) {
    *(s32*)(self + 0x3CC) = v;
    func_000DB420((int)(self + 0x460));
}
