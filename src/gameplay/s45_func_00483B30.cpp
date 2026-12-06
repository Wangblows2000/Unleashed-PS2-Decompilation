#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" void* func_00168CE0();
extern "C" CVector func_00183720(void* p);
extern "C" void func_00183320(void* a, void* b);
extern "C" void func_00483B30(u8* t) {
    void* s = func_00168CE0();
    if (!t[0x14]) {
        CVector tmp = func_00183720(s);
        func_00183320(s, t + 0x20);
        t[0x14] = 1;
    }
}
