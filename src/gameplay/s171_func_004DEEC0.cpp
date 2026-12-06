#include "common.h"
struct L4DEEC0 { char b[0x2C]; s32 a; f32 c; s32 d; };
extern "C" void func_00265B20(void* buf, int size, int flags, void* owner);
extern "C" void* func_000D6BD0(unsigned int n);
class CC_GimMissPointMarker { public: char pad[0x2B0]; CC_GimMissPointMarker(L4DEEC0* d); void* operator new(unsigned int n) { return func_000D6BD0(n); } };
extern "C" CC_GimMissPointMarker* func_004DEEC0(void* owner) {
    L4DEEC0 d;
    func_00265B20(&d, 0x38, 0x10060002, owner);
    d.c = 1.0f;
    d.a = 0;
    d.d = 0;
    return new CC_GimMissPointMarker(&d);
}
