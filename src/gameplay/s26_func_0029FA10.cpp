#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(void*, void*);
extern "C" char* func_0029FA10(char* a0, char* a1) {
    *(u8*)a0 = *(u8*)a1;
    func_000DB420(a0 + 0x10, a1 + 0x10);
    func_000DB420(a0 + 0x20, a1 + 0x20);
    func_000DB420(a0 + 0x30, a1 + 0x30);
    return a0;
}
