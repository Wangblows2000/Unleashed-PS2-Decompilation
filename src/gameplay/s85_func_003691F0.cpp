#include "common.h"
struct V { char b[16]; };
extern "C" s32 func_00119AD0(void* h);
extern "C" void func_001192E0(void* h, s32 t, s32* out);
extern "C" void func_000DCC90(V* o, s32 v);
extern "C" void func_000F98C0(V* o, V* s);
extern "C" void func_0036D590(void* self, V* o, s32* out);
extern "C" s32 D_0076062C[];
extern "C" s32 D_00760630[];
extern "C" char* func_00420340();
extern "C" void func_000D2760(V* o, s32 f);
extern "C" s32 func_003691F0(void* self, void* h) {
    s32 t = func_00119AD0(h);
    if (t == 2) {
        struct W { s32 pad[2]; V b; V a; s32 n; s32 r; } w;
        w.n = 0;
        if (!(t < 2)) func_001192E0(h, 2, &w.n);
        func_000DCC90(&w.a, w.n);
        func_000F98C0(&w.b, &w.a);
        func_0036D590(self, &w.b, &w.r);
        func_000D2760(&w.b, -1);
        s32 res = w.r;
        if (res < D_0076062C[0] || D_00760630[0] < res) res = 0;
        else res = *(s32*)(func_00420340() + res * 4 + 0x35A8);
        func_000D2760(&w.a, -1);
        return res;
    }
    return -1;
}
