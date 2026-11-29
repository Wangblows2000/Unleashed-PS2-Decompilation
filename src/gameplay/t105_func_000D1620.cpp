#include "common.h"
extern "C" int func_00286520(void* self);
extern "C" void* func_002864C0(void* self);
extern "C" void func_00287F60(void* o, u32* c);
extern "C" void func_000D1620(void* self, f32 r, f32 g, f32 b, f32 a) {
    if (func_00286520(self)) {
        u32 c = (((u32)(r * 255.0f) & 0xFF) << 24) | (((u32)(g * 255.0f) & 0xFF) << 16) | (((u32)(b * 255.0f) & 0xFF) << 8) | ((u32)(a * 255.0f) & 0xFF);
        func_00287F60(func_002864C0(self), &c);
    }
}
