#include "common.h"
extern "C" void func_000DCC90(void*, int);
extern "C" void func_000D2760(void*, int);
extern "C" void func_000F98C0(void*, const void*);
struct T {
    int a, b, c;
    T(int v) { func_000DCC90(this, v); }
    T(const T& o) { func_000F98C0(this, &o); }
    ~T() { func_000D2760(this, -1); }
};
extern "C" int func_00119AD0(void*);
extern "C" void func_001192E0(void*, int, int*);
extern "C" void func_00119170(void*, int, int*);
extern "C" bool func_00371CD0(void*, T, T, int);
inline int getA(void* L, int n, int i) { int v = 0; if (n >= i) func_001192E0(L, i, &v); return v; }
inline int getB(void* L, int n, int i) { int v = 0; if (n >= i) func_00119170(L, i, &v); return v; }
extern "C" int func_00371E60(void* self, void* L) {
    int n = func_00119AD0(L);
    if (n == 4) {
        int a = 0;
        if (n >= 2) func_001192E0(L, 2, &a);
        T t1(a);
        int b = 0;
        if (n >= 3) func_001192E0(L, 3, &b);
        T t2(b);
        int c = 0;
        if (n >= 4) func_00119170(L, 4, &c);
        int cv = c;
        return func_00371CD0(self, t1, t2, cv);
    } else if (n == 3) {
        int a = 0;
        if (n >= 2) func_001192E0(L, 2, &a);
        T t1(a);
        int b = 0;
        if (n >= 3) func_001192E0(L, 3, &b);
        T t2(b);
        return func_00371CD0(self, t1, t2, 0);
    }
    return -1;
}
