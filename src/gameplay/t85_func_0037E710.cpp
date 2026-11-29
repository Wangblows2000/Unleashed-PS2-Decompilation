#include "common.h"
// Periodic timer (TENTATIVE): counts +0xAF0 down by dt/60; on expiry updates +0xA60 from func_0037E6F0,
// calls func_0037EAF0 with a copy of the vector at +0x520 and rearms with 0.2 + 0.6 * random
// (func_00680488 = rand, TENTATIVE); while +0xA10 is set, clears it when func_002F8B40 returns 4.
class C_0084A2C0 {
public:
    char pad[0xC];
    C_0084A2C0(const C_0084A2C0& o);
    virtual ~C_0084A2C0() {}
};
extern "C" void func_001F9760(C_0084A2C0* d, const C_0084A2C0* s);
inline C_0084A2C0::C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
extern "C" C_0084A2C0 func_0037E6F0(char* self);
extern "C" C_0084A2C0 func_000DB420(void* a, const C_0084A2C0& b);
extern "C" s32 func_00680488(void);
extern "C" void func_0037EAF0(char* self, C_0084A2C0 v);
extern "C" s32 func_002F8B40(char* self, void* p);
extern "C" void func_0037E710(char* self, f32 dt) {
    *(f32*)(self + 0xAF0) -= dt / 60.0f;
    if (*(f32*)(self + 0xAF0) <= 0.0f) {
        func_000DB420(self + 0xA60, func_0037E6F0(self));
        f32 r = 4.656613e-10f * (f32)func_00680488();
        func_0037EAF0(self, *(C_0084A2C0*)(self + 0x520));
        if (*(s32*)(self + 0xA10)) {
            *(f32*)(self + 0xAF0) = 0.2f + 0.6f * r;
            if (func_002F8B40(self, self + 0xA70) == 4) *(s32*)(self + 0xA10) = 0;
        } else {
            *(f32*)(self + 0xAF0) = 0.2f + 0.6f * r;
        }
    }
}
