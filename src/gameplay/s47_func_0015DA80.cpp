#include "common.h"
extern "C" {
void func_001192E0(void* a, int b, void* c);
int func_00119400(void* a, int b);
int func_0011AB80(void* a, void* b);
void* func_0011B900(void* a, int b);
void func_0067EB10(void* a, int b, int c);
int func_00683058(void* a, int b);
void func_001170E0(void* a, int b);
void func_00116C00(void* a, int b, int c);
void func_001174D0(void* a, int b);
extern char D_007AD080[];
int func_0015DA80(void* a) {
    int x, y;
    void* t;
    int n, s;
    func_001192E0(a, 2, &x);
    func_001192E0(a, 3, &y);
    if (func_00119400(a, 3) == 0) {
        return func_0011AB80(a, D_007AD080);
    }
    n = func_00119400(a, 2) + 1;
    t = func_0011B900(a, n);
    func_0067EB10(t, x, n);
    s = func_00683058(t, y);
    func_001170E0(a, 0);
    while (s != 0) {
        func_00116C00(a, s, -1);
        func_001174D0(a, -2);
        s = func_00683058(0, y);
    }
    return 1;
}
}
