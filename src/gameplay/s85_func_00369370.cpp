#include "common.h"
struct V { char b[16]; };
extern "C" s32 func_00119AD0(void* h);
extern "C" void func_001192E0(void* h, s32 t, s32* out);
extern "C" void func_000DCC90(V* o, s32 v);
extern "C" void func_000F98C0(V* o, V* s);
extern "C" void func_0036D590(void* self, V* o, s32* out);
extern "C" s32 func_00368AF0(void* self, s32 r);
extern "C" void func_000D2760(V* o, s32 f);
extern "C" s32 func_00369370(void* self, void* h) {
    s32 t = func_00119AD0(h);
    if (t == 2) {
        struct W { s32 pad[2]; V b; V a; s32 n; s32 r; } w;
        w.n = 0;
        if (!(t < 2)) func_001192E0(h, 2, &w.n);
        func_000DCC90(&w.a, w.n);
        func_000F98C0(&w.b, &w.a);
        func_0036D590(self, &w.b, &w.r);
        func_000D2760(&w.b, -1);
        s32 res = func_00368AF0(self, w.r) & 0xFFFF;
        func_000D2760(&w.a, -1);
        return res;
    }
    return -1;
}
