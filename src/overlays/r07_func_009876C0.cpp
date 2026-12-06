#include "common.h"
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER() {}
    virtual ~CVector_LANCER() {}
};
struct M { u8 b[0x40]; };
struct E;
struct Arr {
    char p[0xC]; E** data; u32 n;
    E* get(const u32& i) { bool ok = data != 0 && i < n; if (ok) return data[i]; return 0; }
};
struct S { u8 p[0xB68]; Arr aB68; };
extern "C" CVector_LANCER func_001F9D00(const M*);
extern "C" CVector_LANCER func_009865F0(const CVector_LANCER&, const CVector_LANCER&);
extern "C" void func_001F9D70(M*, const CVector_LANCER*);
extern "C" void func_0048C370(E*, M*, s32, f32);
extern "C" void func_0048D490(M*, void*, u32, s32, s32);
extern "C" void func_009876C0(S* s, s32 a, const CVector_LANCER& v, f32 f) {
    for (s32 i = 0; i < s->aB68.n; i++) {
        M mm;
        func_0048D490(&mm, &s->aB68, i, a, 0);
        func_001F9D70(&mm, &func_009865F0(func_001F9D00(&mm), v));
        func_0048C370(s->aB68.get(i), &mm, 1, f);
    }
}
