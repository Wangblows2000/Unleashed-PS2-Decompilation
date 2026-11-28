#include "common.h"
struct O32 { void* p; };
extern "C" f32 func_00238390(void*);
extern "C" s32 func_003225D0(O32*, s32, f32);
extern "C" s32 func_003227C0(O32* self, s32 b, f32 s) {
    if (self->p) {
        return func_003225D0(self, b, s * func_00238390(self->p));
    }
    return 0;
}
