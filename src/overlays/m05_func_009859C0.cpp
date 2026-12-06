#include "common.h"
class CVector_GAIA_1ST {
public:
    f32 x, y, z;
    CVector_GAIA_1ST(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_GAIA_1ST() {}
};
struct Mtx { char b[0x40]; };
struct Ent { const char* name; s32 v; };
struct S {
    u8 p0[0x4D0]; Mtx m4D0; u8 p1[0x594 - 0x510]; void* w594; u8 p2[0xF00 - 0x598]; Mtx mF00; Mtx mF40;
};
extern "C" Ent D_0098E014[];
extern "C" char D_0098E240[];
extern "C" const CVector_GAIA_1ST D_0098DF90;
extern "C" const CVector_GAIA_1ST D_0098DFA0;
extern "C" s32 func_00681890(const char*, const char*);
extern "C" s32 func_0039CCF0(void*, const char*, Mtx*, Mtx*);
extern "C" void func_001FA490(Mtx*, const Mtx*);
extern "C" void func_001FA070(Mtx*, const CVector_GAIA_1ST&);
extern "C" void func_001F9FE0(Mtx*, s32);
extern "C" CVector_GAIA_1ST func_001F9D00(const Mtx*);
extern "C" void func_001F9D70(Mtx*, const CVector_GAIA_1ST&);
extern "C" CVector_GAIA_1ST func_00985D30(const CVector_GAIA_1ST&, const CVector_GAIA_1ST&);
extern "C" CVector_GAIA_1ST func_00985D20(const CVector_GAIA_1ST&, f32);
static inline void getMtx(S* s, u32 idx, Mtx* out) {
    const char* name = D_0098E014[idx].name;
    if (!s->w594 || !func_00681890(name, D_0098E240) || !func_0039CCF0(s->w594, name, out, &s->m4D0))
        func_001FA490(out, &s->m4D0);
}
extern "C" void func_009859C0(S* s, u32 idx, Mtx* out) {
    switch (idx) {
    case 0:
    case 1: {
        getMtx(s, idx, out);
        func_001FA070(out, D_0098DF90);
        func_001F9FE0(out, -0x3FFF);
        CVector_GAIA_1ST v = func_001F9D00(out);
        func_001F9D70(out, func_00985D30(v, CVector_GAIA_1ST(0.0f, -100.0f, 0.0f)));
        break;
    }
    case 2:
    case 3: {
        getMtx(s, idx, out);
        func_001FA070(out, func_00985D20(D_0098DF90, 2.2f));
        CVector_GAIA_1ST v = func_001F9D00(out);
        func_001F9D70(out, func_00985D30(v, D_0098DFA0));
        break;
    }
    case 4:
    case 5: {
        getMtx(s, idx, out);
        func_001FA070(out, D_0098DF90);
        CVector_GAIA_1ST v = func_001F9D00(out);
        func_001F9D70(out, func_00985D30(v, D_0098DFA0));
        break;
    }
    case 6:
        func_001FA490(out, &s->mF00);
        return;
    case 7:
        func_001FA490(out, &s->mF40);
        break;
    case 8:
    case 9:
        getMtx(s, idx, out);
        func_001FA070(out, func_00985D20(D_0098DF90, 2.0f));
        break;
    }
}
