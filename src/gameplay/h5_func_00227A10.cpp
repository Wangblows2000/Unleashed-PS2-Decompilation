/*
 * func_00227A10 -- SLUS_218.46, 0x00227A10, 88 bytes. Names are placeholders.
 * If idx < self->0xC (u32): returns the float at *(self+0x4) + idx*44. Otherwise calls virtual slot 3
 * of self with idx and returns its float result.
 * TENTATIVE: parameter types and names; element size 44; vtable address unknown (class with 4 virtuals).
 */
#include "common.h"
struct H5V227A10 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual f32 s3(s32 a);
    void* f4;
    u8 pad8[4];
    u32 fC;
};
extern "C" f32 func_00227A10(H5V227A10* self, u32 idx) {
    if (idx >= self->fC) {
        return self->s3((s32)idx);
    }
    return *(f32*)((u8*)self->f4 + idx * 44);
}
