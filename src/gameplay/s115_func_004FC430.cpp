#include "common.h"
struct SC430 { char pad[0xC]; s32 fC; s32 f10; s32 f14; };
extern "C" SC430* D_00873A0C;
extern "C" void func_004FD320(SC430*);
extern "C" void func_005396D0(void*, void*, s32, s32);
extern "C" void func_004FE0E0(void*, SC430*, s32*, s32*);
extern "C" void func_000D6BF0(void*);
extern "C" void* func_004F73E0();
extern "C" void func_004F7510(void*);
extern "C" u8 D_006FEFF0[];
inline void lvl3(SC430* t, SC430* a) {
    if (a) {
        char out[4];
        s32 v28;
        s32 p24;
        p24 = (s32)((char*)t + 0x10);
        v28 = t->f14;
        func_004FE0E0(out, a, &v28, &p24);
    }
}
inline void lvl2b(SC430* t, SC430* a) { if (a) lvl3(t, a); }
inline void lvl2(SC430* t, SC430* a) { if (a) lvl2b(t, a); }
inline void lvl1(SC430* t) {
    if (t) {
        func_005396D0((char*)t + 0x20, D_006FEFF0, 0x124, 2);
        lvl2(t, (SC430*)((char*)t + 0xC));
        func_000D6BF0(t);
    }
}
extern "C" void func_004FC430() {
    if (D_00873A0C) func_004FD320(D_00873A0C);
    SC430* s = D_00873A0C;
    if (s) {
        lvl1(s);
        D_00873A0C = 0;
    }
    if (func_004F73E0()) func_004F7510(func_004F73E0());
}
