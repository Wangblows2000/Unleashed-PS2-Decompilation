#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_0016E680(void*);
extern "C" void func_001DF480(void*, CVector&, void*, void*);
extern "C" void func_001E05F0(char* a) {
    CVector t = func_0016E680(a);
    func_001DF480(a, t, a + 0xDB0, a + 0x1030);
}
