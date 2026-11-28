#include "common.h"
struct V3_3178C0 { f32 x; f32 y; f32 z; };
struct H3178C0 { char pad[4]; V3_3178C0* p; };
extern "C" void func_003178C0(V3_3178C0* dst, H3178C0* src) {
    V3_3178C0 t = *src->p;
    *dst = t;
}
