#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(void* p, int x);
struct S { char pad[0xC]; int st; char pad2[0x20-0x10]; };
extern "C" void func_00279C30(S* s, int x) {
    if (s->st) {
        s->st = 2;
        func_000DB420((char*)s + 0x20, x);
    }
}
