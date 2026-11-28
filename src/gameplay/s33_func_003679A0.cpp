#include "common.h"
struct T { char b[16]; };
struct L { char pad[8]; T b; T a; };
extern "C" int func_00119AD0(void* s);
extern "C" void func_001192E0(void* s, int k, int* out);
extern "C" void func_000DCC90(T*, int);
extern "C" void func_000F98C0(T*, T*);
extern "C" void func_0036E750(void*, T*, int*);
extern "C" void func_000D2760(T*, int);
extern "C" int func_003679A0(void* self, void* s) {
    int n = func_00119AD0(s);
    if (n == 2) {
        int out;
        int v = 0;
        L l;
        if (n >= 2) func_001192E0(s, 2, &v);
        func_000DCC90(&l.a, v);
        func_000F98C0(&l.b, &l.a);
        func_0036E750(self, &l.b, &out);
        func_000D2760(&l.b, -1);
        func_000D2760(&l.a, -1);
        return 0;
    }
    return -1;
}
