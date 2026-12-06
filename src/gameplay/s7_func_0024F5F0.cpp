#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(char*, char*);
extern "C" int func_0024F5F0(char* self, char* o) {
    func_000DB420(o + 0x10, self + 0x1490);
    *(f32*)(o + 0x20) = *(f32*)(self + 0x14B0);
    *(u8*)(o + 0x24) = *(u8*)(self + 0x37C) != 0;
    return 1;
}
