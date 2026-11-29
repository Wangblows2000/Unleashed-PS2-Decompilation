#include "common.h"
extern "C" int func_00119AD0(void* p);
extern "C" void func_001192E0(void* p, int i, int* out);
extern "C" void func_000DCC90(void* s, int v);
extern "C" void func_000F98C0(void* d, void* s);
extern "C" void func_000D2760(void* s, int f);
extern "C" void func_003651D0(void* self, void* a, void* b);
struct S16 { int w[3]; };
extern "C" int func_003658F0(char* self, void* p) {
    int a, b;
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
        func_000F98C0(&t2, &s2);
        func_003651D0(self, &t1, &t2);
        func_000D2760(&t2, -1);
        func_000D2760(&t1, -1);
        func_000D2760(&s2, -1);
        func_000D2760(&s1, -1);
        return 0;
    }
    if (n == 1) {
        *(s32*)(self + 0xA010) = 9;
        *(s32*)(self + 0xA014) = 0x5D;
        return 0;
    }
    return -1;
}
