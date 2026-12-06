#include "common.h"
struct V { char b[16]; };
extern "C" s32 func_00119AD0(void* h);
extern "C" void sq_getstring(void* h, s32 t, s32* out);
extern "C" void func_000DCC90(V* o, const char* s);
extern "C" void BasicString_AssignCStr(V* o, s32 v);
extern "C" void func_000F98C0(V* o, V* s);
extern "C" void func_0036D590(void* self, V* o, s32* out);
extern "C" void func_0036C800(void* self);
extern "C" void func_0036C830(void* self, s32 r);
extern "C" void func_000D2760(V* o, s32 f);
extern "C" char D_007EB038[];
extern "C" s32 func_0036E000(void* self, void* h) {
    s32 t = func_00119AD0(h);
    if (t == 1) {
        func_0036C800(self);
        return 0;
    }
    if (t == 2) {
        struct W { s32 pad[2]; V b; V a; s32 n; s32 r; } w;
        func_000DCC90(&w.a, D_007EB038);
        w.n = 0;
        if (!(t < 2)) sq_getstring(h, 2, &w.n);
        BasicString_AssignCStr(&w.a, w.n);
        func_000F98C0(&w.b, &w.a);
        func_0036D590(self, &w.b, &w.r);
        func_000D2760(&w.b, -1);
        func_0036C830(self, w.r);
        func_000D2760(&w.a, -1);
        return 0;
    }
    return -1;
}
