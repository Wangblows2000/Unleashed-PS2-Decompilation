#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector_GAIA_1ST {
public:
    f32 x, y, z;
    CVector_GAIA_1ST() { func_001F94C0(this); }
    virtual ~CVector_GAIA_1ST() {}
};
struct Q { u8 b[0x40]; };
struct S { u8 p0[0x4D0]; Q m4D0; u8 p1[0x520 - 0x510]; CVector_GAIA_1ST v520; u8 p2[0x594 - 0x530]; s32 h594; u8 p3[0x1054 - 0x598]; s32 idx; };
extern "C" Q D_007C2DE0;
extern "C" char D_0098DF68[];
extern "C" char D_0098DF78[];
extern "C" char D_0098E240[];
extern "C" void func_001FA490(Q*, const Q*);
extern "C" s32 func_00681890(const char*, const char*);
extern "C" s32 func_0039CCF0(s32, const char*, Q*, Q*);
extern "C" CVector_GAIA_1ST func_001F9D00(const Q&);
extern "C" CVector_GAIA_1ST func_00986110(CVector_GAIA_1ST& a, const CVector_GAIA_1ST& b);
extern "C" void func_00985D40(S*, s32, CVector_GAIA_1ST*);
static inline void blk(S* s, s32 a, Q& m, CVector_GAIA_1ST& v, char* n) {
    if (!(s->h594 && func_00681890(n, D_0098E240) && func_0039CCF0(s->h594, n, &m, &s->m4D0))) {
        func_001FA490(&m, &s->m4D0);
    }
    func_00986110(v, func_001F9D00(m));
    func_00985D40(s, a, &v);
}
extern "C" void func_00985E30(S* s, s32 a) {
    Q m;
    func_001FA490(&m, &D_007C2DE0);
    CVector_GAIA_1ST v;
    switch (s->idx) {
    case 0:
        blk(s, a, m, v, D_0098DF68);
        break;
    case 1:
        blk(s, a, m, v, D_0098DF78);
        break;
    case 2:
        blk(s, a, m, v, D_0098DF78);
        blk(s, a, m, v, D_0098DF68);
        break;
    default:
        func_00985D40(s, a, &s->v520);
        break;
    }
}
