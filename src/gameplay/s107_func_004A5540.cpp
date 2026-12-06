#include "common.h"
struct T {
    char pad[0x30];
    f32 f30, f34; char p1[8]; f32 f40, f44, f48, f4c, f50, f54, f58, f5c, f60, f64, f68, f6c, f70, f74, f78, f7c, f80, f84; s32 f88; f32 f8c;
};
extern "C" void func_00265B20(void* d, s32 a, s32 b, void* c);
extern "C" void* func_000D6BD0(u32 n);
class CC_EnmDarkGaiaFlyingHand { public: char pad[0xB40]; CC_EnmDarkGaiaFlyingHand(void* a); };
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern f32 D_008705CC, D_008706FC;
extern "C" void* func_004A5540(f32* self) {
    T t;
    func_00265B20(&t, 0x90, 0x20000020, self);
    t.f30 = 1.0f;
    t.f34 = D_008705CC;
    t.f40 = self[0];
    t.f44 = self[1];
    t.f48 = self[2];
    t.f4c = 0.0f;
    t.f50 = 0.0f;
    t.f54 = 0.0f;
    t.f58 = 1.0f;
    t.f5c = 0.5f;
    t.f60 = 0.5f;
    t.f64 = 0.5f;
    t.f68 = 20.0f;
    t.f6c = 5.0f;
    t.f70 = 0.5f;
    t.f74 = 0.5f;
    t.f78 = 1.0f;
    t.f7c = D_008706FC;
    t.f80 = 40.0f;
    t.f84 = 2.0f;
    t.f88 = 7;
    t.f8c = 0.5f;
    return new CC_EnmDarkGaiaFlyingHand(&t);
}
