// near miss: 16/27, lower clamp compiles to bc1fl skip instead of bc1tl mov.s
#include "common.h"
extern "C" f32 func_001D9470(void* self);
extern "C" void func_001D93F0(void* self, f32 v);
extern "C" void func_001D92D0(void* self, f32 x) {
    f32 v = (1.0f < x) ? 1.0f : x;
    f32 c = 0.0f;
    if (0.0f <= v) {
        c = v;
    }
    func_001D93F0(self, c * func_001D9470(self));
}
