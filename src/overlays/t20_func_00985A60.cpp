#include "common.h"
extern "C" void func_00517E30(void*, s32);
struct CVector_GAIA_2ND { f32 x, y, z; CVector_GAIA_2ND() {} CVector_GAIA_2ND(s32 v) { func_00517E30(this, v); } virtual ~CVector_GAIA_2ND() {} };
struct M { char b[0x40]; };
struct P { s32 p; };
struct G { P* o; };
extern G* D_00872D68;
extern "C" char D_0099D5F0[];
struct T { u8 p0[0x4D0]; u8 unk4D0[0x594 - 0x4D0]; void* unk594; };
extern "C" void func_0039CCF0(void*, const char*, M*, void*);
extern "C" CVector_GAIA_2ND func_001F9D00(const M&);
extern "C" CVector_GAIA_2ND func_009853F0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" void func_001F92F0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" void func_001F94D0(CVector_GAIA_2ND*, f32);
extern "C" void func_001F92E0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" void func_00985A60(T* s, CVector_GAIA_2ND* v, f32 f) {
    M m;
    func_0039CCF0(s->unk594, D_0099D5F0, &m, s->unk4D0);
    func_009853F0(v, func_001F9D00(m));
    if (f != 1.0f) {
        s32 base = D_00872D68->o ? D_00872D68->o->p : 0;
        CVector_GAIA_2ND t(base + 0x14C);
        func_001F92F0(v, t);
        func_001F94D0(v, f);
        func_001F92E0(v, t);
    }
}
