/*
 * func_000FEFF0 -- SLUS_218.46, 0x000FEFF0, 76 bytes. Names are placeholders.
 * Allocates via func_0051CD00 from global D_00872D78 and writes a 3x3 identity at offsets
 * 0x0/0x14/0x28 with zeros elsewhere (stride 0x10 rows).
 * TENTATIVE: global type; layout of the object.
 */
#include "common.h"
extern "C" void* D_00872D78;
extern "C" void* func_0051CD00(void* a);
struct H0FEFF0 {
    f32 m00;
    f32 m01;
    f32 m02;
    u8 pad0C[4];
    f32 m10;
    f32 m11;
    f32 m12;
    u8 pad1C[4];
    f32 m20;
    f32 m21;
    f32 m22;
};
extern "C" void func_000FEFF0(void) {
    H0FEFF0* m = (H0FEFF0*)func_0051CD00(D_00872D78);
    if (m == 0) {
        return;
    }
    m->m00 = 1.0f;
    m->m10 = 0.0f;
    m->m20 = 0.0f;
    m->m01 = 0.0f;
    m->m11 = 1.0f;
    m->m21 = 0.0f;
    m->m02 = 0.0f;
    m->m12 = 0.0f;
    m->m22 = 1.0f;
}
