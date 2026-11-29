#include "common.h"
struct V { char b[16]; };
extern "C" s32 func_00119AD0(void* h);
extern "C" void func_001192E0(void* h, s32 t, s32* out);
extern "C" void func_000DCC90(V* o, s32 v);
extern "C" void func_000F98C0(V* o, V* s);
extern "C" void func_00365480(void* self, V* o);
extern "C" void func_000D2760(V* o, s32 f);
extern "C" s32 func_00365CD0(char* self, void* h) {
    s32 t = func_00119AD0(h);
    if (t == 1) {
        *(s32*)(self + 0xA014) = 0x5D;
        return 0;
    }
    if (t == 2) {
        struct W { V b; char a[12]; s32 n; } w;
        w.n = 0;
        if (!(t < 2)) func_001192E0(h, 2, &w.n);
        func_000DCC90((V*)w.a, w.n);
        func_000F98C0(&w.b, (V*)w.a);
        func_00365480(self, &w.b);
        func_000D2760(&w.b, -1);
        func_000D2760((V*)w.a, -1);
        return 0;
    }
    return -1;
}
