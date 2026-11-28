/*
 * func_002436D0 -- SLUS_218.46, 0x002436D0, 92 bytes. Names are placeholders.
 * TENTATIVE: parameter and callee types; see body.
 */
#include "common.h"
extern "C" f32 D_0075D580[3];
extern "C" void func_000D7A80(u8* a, void* b);
extern "C" void func_000D8410(u8* a, void* b, s32 c);
extern "C" void func_002436D0(u8* a0, void* a1) {
    f32 v[3];
    v[0] = D_0075D580[0];
    v[1] = D_0075D580[1];
    v[2] = D_0075D580[2];
    func_000D7A80(a0 + 0x6C, a1);
    func_000D8410(a0 + 0x6C, v, 2);
}
