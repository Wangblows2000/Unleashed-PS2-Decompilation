#include "common.h"
extern "C" s32 func_00680488();
static inline f32 Sgn() { return (func_00680488() & 1) ? 1.0f : -1.0f; }
#define F(o, t) (*(t*)(self + (o)))
extern "C" void func_004CB980(char* self, f32* a, f32* b) {
    if (F(0x9C, f32) <= 0.0f) return;
    F(0x9C, f32) = F(0x9C, f32) - *(f32*)(F(0x0, char*) + 0x564);
    f32 s = F(0xA4, f32) * (F(0x9C, f32) / F(0xA0, f32));
    switch (F(0x98, s32)) {
    case 0:
        a[0] = a[0] + s * Sgn();
        a[1] = a[1] + 3.0f * (s * Sgn());
        a[2] = a[2] + s * Sgn();
        b[0] = b[0] + s * Sgn();
        b[1] = b[1] + 3.0f * (s * Sgn());
        b[2] = b[2] + s * Sgn();
        break;
    case 1:
        a[0] = a[0] + s * Sgn();
        a[1] = a[1] + s * Sgn();
        a[2] = a[2] + 5.0f * (s * Sgn());
        b[0] = b[0] + s * Sgn();
        b[1] = b[1] + s * Sgn();
        b[2] = b[2] + 5.0f * (s * Sgn());
        break;
    case 2: {
        a[0] = a[0] + 0.5f * (s * Sgn());
        a[2] = a[2] + 0.5f * (s * Sgn());
        s32 bb = (func_00680488() & 1) != 0;
        a[1] = a[1] + s * (bb ? 1.0f : -1.0f);
        break;
    }
    }
}
