#include "common.h"
extern "C" void func_001F94C0(void*);
struct C_0086DC28 { f32 x; f32 y; f32 z; C_0086DC28() { func_001F94C0(this); } virtual ~C_0086DC28() {} };
struct M4 { s32 id; f32 b, c, d; };
struct P { u8 p[0xB8]; f32 fB8, fBC, fC0; };
struct S { u8 p[0x994]; P* p994; };
extern "C" void func_00448070(P*, C_0086DC28*);
extern "C" void func_00447FE0(P*, s32, C_0086DC28*, f32);
extern "C" s32 func_00989C80(S* s, const M4* msg) {
    M4 m = *msg;
    if (m.id != -1) {
        if (m.id == 9) {
            C_0086DC28 t;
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
