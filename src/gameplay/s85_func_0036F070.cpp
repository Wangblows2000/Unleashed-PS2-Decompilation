#include "common.h"
struct V { char b[16]; };
struct Z3 { s32 v[3]; Z3() { volatile s32* p = v; for (u32 i = 0; i < 3; i++) p[i] = 0; } };
extern "C" s32 func_00119AD0(void* h);
extern "C" void sq_getstring(void* h, s32 t, s32* out);
extern "C" void sq_getinteger(void* h, s32 t, s32* out);
extern "C" void BasicString_AssignCStr(V* o, s32 v);
extern "C" void func_000F98C0(V* o, V* s);
extern "C" void func_0036F170(void* self, V* o, s32* out);
extern "C" void func_0036D1B0(void* self, s32 r, s32 x);
extern "C" void func_000D2760(V* o, s32 f);
extern "C" s32 func_0036F070(void* self, void* h) {
    s32 t = func_00119AD0(h);
    if (t == 3) {
        struct W { s32 pad[2]; V b; Z3 a; s32 n; s32 m; s32 r; } w;
        w.n = 0;
        if (!(t < 2)) sq_getstring(h, 2, &w.n);
        BasicString_AssignCStr((V*)&w.a, w.n);
        w.m = 0;
        if (!(t < 3)) sq_getinteger(h, 3, &w.m);
        s32 m = w.m;
        func_000F98C0(&w.b, (V*)&w.a);
        func_0036F170(self, &w.b, &w.r);
        func_000D2760(&w.b, -1);
        func_0036D1B0(self, w.r, (u16)m);
        func_000D2760((V*)&w.a, -1);
        return 0;
    }
    return -1;
}
