#include "common.h"
extern "C" int func_00119AD0(void* p);
extern "C" void func_001192E0(void* p, int i, int* out);
extern "C" void func_000DCC90(void* s, int v);
extern "C" void func_000F98C0(void* d, void* s);
extern "C" void func_000D2760(void* s, int f);
extern "C" void func_0036D590(void* self, void* s, int* out);
extern "C" void func_00366DE0(void* self, void* s, int* out);
extern "C" int func_003671D0(void* self, int a, int b);
struct S16 { int w[4]; };
extern "C" int func_00366CC0(void* self, void* p) {
    int r1, r2, a, b;
    S16 s1; S16 s2; S16 t1; S16 t2;
    int n = func_00119AD0(p);
    if (n == 3) {
        a = 0;
        if (n >= 2) func_001192E0(p, 2, &a);
        func_000DCC90(&s1, a);
        b = 0;
        if (n >= 3) func_001192E0(p, 3, &b);
        func_000DCC90(&s2, b);
        func_000F98C0(&t1, &s1);
        func_0036D590(self, &t1, &r1);
        func_000D2760(&t1, -1);
        func_000F98C0(&t2, &s2);
        func_00366DE0(self, &t2, &r2);
        func_000D2760(&t2, -1);
        int r = func_003671D0(self, r1, r2);
        func_000D2760(&s2, -1);
        func_000D2760(&s1, -1);
        return r;
    }
    return -1;
}
