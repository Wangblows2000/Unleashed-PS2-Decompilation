#include "common.h"
extern "C" s32 func_0039CC10(void* s);
struct R25AD50 { char pad[4]; s16 lo; s16 hi; };
extern "C" R25AD50* func_0039CD70(void* s, s32 a);
struct S25AD50 { char pad[0x108]; s32 f108; char p1[4]; f32 f110; };
extern "C" void func_0025AD50(S25AD50* s, f32 f) {
    if (func_0039CC10(s)) {
        if (!(f < (f32)func_0039CD70(s, s->f108)->lo)) {
            if (f <= (f32)(func_0039CD70(s, s->f108)->hi - 1)) {
                s->f110 = f;
            }
        }
    }
}
