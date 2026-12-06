#include "common.h"
extern "C" {
void sq_getstring(void* a, int b, void* c);
int func_00119400(void* a, int b);
int sq_throwerror(void* a, void* b);
void* func_0011B900(void* a, int b);
void func_0067EB10(void* a, int b, int c);
int func_00683058(void* a, int b);
void func_001170E0(void* a, int b);
void sq_pushstring(void* a, int b, int c);
void func_001174D0(void* a, int b);
extern char D_007AD080[];
int _string_split(void* a) {
    int x, y;
    void* t;
    int n, s;
    sq_getstring(a, 2, &x);
    sq_getstring(a, 3, &y);
    if (func_00119400(a, 3) == 0) {
        return sq_throwerror(a, D_007AD080);
    }
    n = func_00119400(a, 2) + 1;
    t = func_0011B900(a, n);
    func_0067EB10(t, x, n);
    s = func_00683058(t, y);
    func_001170E0(a, 0);
    while (s != 0) {
        sq_pushstring(a, s, -1);
        func_001174D0(a, -2);
        s = func_00683058(0, y);
    }
    return 1;
}
}
/* _string_split was func_0015DA80 (address 0x0015DA80); evidence: analysis/naming/names.csv */
