#include "common.h"
struct L487540 { char b[0x30]; s32 f[12]; };
extern "C" void func_00265B20(void* buf, int size, int flags, void* owner);
extern "C" void* func_000D6BD0(unsigned int n);
class CC_GimEvilBigElevator { public: char pad[0x2D0]; CC_GimEvilBigElevator(L487540* d); void* operator new(unsigned int n) { return func_000D6BD0(n); } };
extern "C" CC_GimEvilBigElevator* func_00487540(void* owner) {
    L487540 d;
    func_00265B20(&d, 0x60, 0x10030019, owner);
    d.f[0] = 0; d.f[1] = 0; d.f[2] = 0; d.f[3] = 0;
    d.f[4] = 0; d.f[5] = 0; d.f[6] = 0; d.f[7] = 0;
    d.f[8] = 0; d.f[9] = 0; d.f[10] = 0; d.f[11] = 0;
    return new CC_GimEvilBigElevator(&d);
}
