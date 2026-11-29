#include "common.h"
struct S44AC { char pad[0x1A8]; s32 v1A8; f32 v1AC; void* v1B0; char pad1[0x24C - 0x1B4]; f32 v24C; s32 v250; u8 v254; u8 v255; };
extern "C" s32 func_001F8160(void*);
extern "C" void func_00460790(S44AC* self, f32 dt) {
    s32 r = func_001F8160(self->v1B0);
    s32 c;
    if (self->v1A8 == 0) c = r; else c = (u8)((r != 0) ^ 1);
    if (c != 0) {
        if (!(self->v24C < self->v1AC)) {
            if (self->v250 == 0) {
                self->v250 = 1;
                self->v254 = 1;
                self->v24C = 0.0f;
                self->v255 = 0;
            }
        }
        self->v24C = self->v24C + dt;
    } else {
        self->v250 = 0;
    }
}
