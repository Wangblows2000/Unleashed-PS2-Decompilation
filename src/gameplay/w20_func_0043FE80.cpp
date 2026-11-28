#include "common.h"
// Scales three floats of an object by a factor that is 1.0f unless func_001DC4D0 reports true. TENTATIVE names.
extern "C" void* func_00170A40();
struct Q { u8 pad[0x20]; f32 f20; u8 p2[4]; f32 f28; f32 f2C; u8 p3[8]; f32 f38; };
extern "C" Q* func_001E6A40(void* p);
extern "C" int func_001DC4D0(void* p);
extern "C" void func_0043FE80(u8* self) {
    void* p = func_00170A40();
    Q* q = func_001E6A40(p);
    f32 f = 1.0f;
    if (func_001DC4D0(p)) f = q->f38;
    *(f32*)(self + 0xCC) = q->f20 * f;
    *(f32*)(self + 0xD0) = q->f28 * f;
    *(f32*)(self + 0xD4) = q->f2C * f;
}
