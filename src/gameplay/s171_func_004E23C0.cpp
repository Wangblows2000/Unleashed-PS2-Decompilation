#include "common.h"
struct S4E23C0 { char pad[0x370]; s32 on; void* p; };
extern "C" f32 func_0039C0D0(void*);
extern "C" f32 func_00473420(S4E23C0*);
extern "C" f32 func_004E23C0(S4E23C0* s) {
    if (s->on) {
        if (s->p) return func_0039C0D0(s->p);
        return 0.0f;
    }
    return func_00473420(s);
}
