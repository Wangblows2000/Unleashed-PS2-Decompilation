#include "common.h"
extern "C" void func_00517E30(void*, s32);
struct CVector_GAIA_1ST { f32 x, y, z; CVector_GAIA_1ST(s32 v) { func_00517E30(this, v); } virtual ~CVector_GAIA_1ST() {} };
struct P { s32 p; };
struct G { P* o; };
struct E { s32 a; s32 b; };
extern G* D_00872D68;
extern E D_0098E060[];
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" s32 func_00985D40(void* x, s32 i) {
    s32 id = D_0098E060[i].a;
    s32 base = D_00872D68->o ? D_00872D68->o->p : 0;
    CVector_GAIA_1ST t(base + 0x14C);
    if ((u32)(i - 9) < 3) { func_002C5C30(id, 0, 0, 0); }
    else { s32 r = func_002C5C30(id, 0, 0, 0); if (D_0098E060[i].b != 0) return r; }
    return -1;
}
