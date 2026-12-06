#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_GAIA_2ND { f32 x, y, z; CVector_GAIA_2ND() { func_001F94C0(this); } virtual ~CVector_GAIA_2ND() {} };
struct P { s32 p; };
struct G { P* o; };
extern G* D_00872D68;
extern u8 D_0099D204[];
extern u8 D_007C2DD0[];
extern "C" CVector_GAIA_2ND func_00985C00(const CVector_GAIA_2ND&, s32);
extern "C" void func_00985C50(void*, s32, const void*);
extern "C" void func_00985B40(void* s, s32 i) {
    if (D_0099D204[i * 16] != 0) {
        CVector_GAIA_2ND t;
        s32 base = D_00872D68->o ? D_00872D68->o->p : 0;
        func_00985C00(t, base + 0x14C);
        func_00985C50(s, i, &t);
    } else {
        func_00985C50(s, i, D_007C2DD0);
    }
}
