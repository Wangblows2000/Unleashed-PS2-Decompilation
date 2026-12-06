#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" int func_001099E0(void*, int);
extern "C" void* func_000D6BD0(unsigned);
extern "C" void GimAdsorbRing_Construct(void*, void*, int, f32, f32);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" int func_001F81F0(const C_0084A2C0&, f32);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_0041EEF0 { public: char pad[0x180]; CC_0041EEF0(const C_0084A2C0&, int); };
extern "C" void func_0041DC30(void*, int);
extern "C" void func_0041DB30(char* self) {
    if (func_001099E0(self, 1)) {
        void* p = func_000D6BD0(0x1C0);
        if (p) GimAdsorbRing_Construct(p, self + 0x174, 0, *(f32*)(self + 0x1A4), *(f32*)(self + 0x1A8));
        *(u16*)(self + 4) |= 1;
    } else {
        int r;
        {
            C_0084A2C0 t = func_001F9D00(self + 0xC0);
            r = func_001F81F0(t, *(f32*)(self + 0x1A8));
        }
        if (r) {
            new CC_0041EEF0(func_001F9D00(self + 0xC0), *(int*)(self + 0x1A0));
            func_0041DC30(self, 0);
            *(u16*)(self + 4) |= 1;
        }
    }
}
