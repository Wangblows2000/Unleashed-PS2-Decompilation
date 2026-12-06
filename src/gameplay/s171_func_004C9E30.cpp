#include "common.h"
struct L4C9E30 { char b[0x2C]; };
extern "C" void func_00265B20(void* buf, int size, int flags, void* owner);
extern "C" void* func_000D6BD0(unsigned int n);
class CC_GimRing2 { public: char pad[0x1E0]; CC_GimRing2(L4C9E30* d); void* operator new(unsigned int n) { return func_000D6BD0(n); } };
extern "C" CC_GimRing2* func_004C9E30(void* owner) {
    L4C9E30 d;
    func_00265B20(&d, 0x2C, 0x10000005, owner);
    return new CC_GimRing2(&d);
}
