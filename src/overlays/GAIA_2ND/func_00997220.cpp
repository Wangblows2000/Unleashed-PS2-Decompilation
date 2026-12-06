#include "common.h"
struct G { u8 p0[0x6F8]; void* unk6F8; };
extern "C" G* D_00872CE8;
struct X { u8 p0[8]; s32 unk8; };
struct T { u8 p0[0x9F0]; X unk9F0; };
extern "C" void func_00298C50(void* a, s32 b, s32 c);
extern "C" void CSSonicFlyCam_vfunc03_GAIA_2ND(void* s, T* t) {
    X* x = &t->unk9F0;
    if (D_00872CE8->unk6F8) {
        if (x->unk8 != -1) {
            func_00298C50(D_00872CE8->unk6F8, x->unk8, 0);
            x->unk8 = -1;
        }
    }
}
