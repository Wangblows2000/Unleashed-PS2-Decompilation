#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector_GAIA_1ST {
public:
    f32 x, y, z;
    CVector_GAIA_1ST() { func_001F94C0(this); }
    virtual ~CVector_GAIA_1ST() {}
};
struct Q { u8 b[0x40]; };
struct S { u8 p0[0x4D0]; Q m4D0; u8 p1[0x594 - 0x510]; s32 h594; u8 p2[0xF00 - 0x598]; Q mF00; Q mF40; };
extern "C" Q D_007C2DE0;
extern "C" s32 D_0098DF70[];
extern "C" s32 D_0098DF80[];
extern "C" char D_0098E240[];
extern "C" Q D_0098DF90;
extern "C" CVector_GAIA_1ST D_0098DFA0;
extern "C" void func_001FA490(Q*, const Q*);
extern "C" void func_001FA070(Q*, const Q*);
extern "C" s32 func_00681890(s32, const char*);
extern "C" s32 func_0039CCF0(s32, s32, Q*, Q*);
extern "C" CVector_GAIA_1ST func_001F9D00(const Q&);
extern "C" CVector_GAIA_1ST func_00986110(CVector_GAIA_1ST& a, const CVector_GAIA_1ST& b);
extern "C" CVector_GAIA_1ST func_00985D30(const CVector_GAIA_1ST& a, const CVector_GAIA_1ST& b);
extern "C" void func_001F9D70(Q*, const CVector_GAIA_1ST&);
extern "C" void func_00986210(S* s) {
    Q m;
    func_001FA490(&m, &D_007C2DE0);
    CVector_GAIA_1ST v;
    if (s->h594) {
        s32 n = D_0098DF70[0];
        if (func_00681890(n, D_0098E240) && func_0039CCF0(s->h594, n, &s->mF00, &s->m4D0)) goto LF00;
    }
    func_001FA490(&s->mF00, &s->m4D0);
LF00:
    func_001FA070(&s->mF00, &D_0098DF90);
    func_00986110(v, func_001F9D00(s->mF00));
    func_001F9D70(&s->mF00, func_00985D30(v, D_0098DFA0));
    if (s->h594) {
        s32 n = D_0098DF80[0];
        if (func_00681890(n, D_0098E240) && func_0039CCF0(s->h594, n, &s->mF40, &s->m4D0)) goto LF40;
    }
    func_001FA490(&s->mF40, &s->m4D0);
LF40:
    func_001FA070(&s->mF40, &D_0098DF90);
    func_00986110(v, func_001F9D00(s->mF40));
    func_001F9D70(&s->mF40, func_00985D30(v, D_0098DFA0));
}
