#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_LANCER { f32 x; f32 y; f32 z; CVector_LANCER() { func_001F94C0(this); } virtual ~CVector_LANCER() {} };
struct M4 { s32 id; f32 b, c, d; };
struct P { u8 p[0xB8]; f32 fB8, fBC, fC0; };
struct S { u8 p[0x994]; P* p994; };
extern "C" void func_00448070(P*, CVector_LANCER*);
extern "C" void func_00447FE0(P*, s32, CVector_LANCER*, f32);
extern "C" s32 func_00989C80(S* s, const M4* msg) {
    M4 m = *msg;
    if (m.id != -1) {
        if (m.id == 9) {
            CVector_LANCER t;
            func_00448070(s->p994, &t);
            func_00447FE0(s->p994, m.id, &t, 0.0f);
        } else {
            func_00447FE0(s->p994, m.id, 0, 0.0f);
        }
    }
    s->p994->fB8 = m.b;
    s->p994->fBC = m.c;
    s->p994->fC0 = m.d;
    return 1;
}
