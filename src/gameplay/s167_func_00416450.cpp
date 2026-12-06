#include "common.h"
extern "C" void func_004165F0(char* s);
extern "C" void GimSonicReel_SendSpringImpulse(char* s);
extern "C" void func_00416450(char* s, f32 dt) {
    f32 v = *(f32*)(s + 0x224) - *(f32*)(s + 0x228) * dt;
    *(f32*)(s + 0x224) = v;
    if (v <= 0.0f) {
        func_004165F0(s);
        GimSonicReel_SendSpringImpulse(s);
    }
}
