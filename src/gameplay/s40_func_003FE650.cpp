#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void*);
extern "C" CVector func_000ED300(const CVector&, void*);
extern "C" CVector func_000DB420(int, const CVector&);
extern "C" int func_003FE650(char* s, char* t) {
    CVector a = func_001F9D00(s + 0xC0);
    CVector b = func_000ED300(a, s + 0x240);
    func_000DB420(*(int*)(t + 0x10), b);
    return 1;
}
