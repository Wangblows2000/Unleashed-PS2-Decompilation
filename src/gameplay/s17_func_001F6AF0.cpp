#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" int func_00170A40();
extern "C" CVector func_00183720(int);
extern "C" void func_00183320(int, void*);
extern "C" void func_001F6AF0(u8* self) {
    int s = func_00170A40();
    if (!self[0x5C]) {
        CVector t = func_00183720(s);
        func_00183320(s, self + 0x60);
        self[0x5C] = 1;
    }
}
