#include "common.h"
extern "C" char D_007AD098[];
extern "C" char D_007AD0A0[];
extern "C" int sq_getinstanceup(void* L, int i, void* out, int z);
extern "C" int sq_getstring(void* L, int i, void* out);
extern "C" int func_00119AD0(void* L);
extern "C" int sq_getinteger(void* L, int i, void* out);
extern "C" int func_0015C220(void* o, int v, void* a, void* b);
extern "C" int func_0015C290(void* o);
extern "C" void func_001170E0(void* L, int n);
extern "C" void func_0015C2A0(void* o, int i, void* out);
extern "C" void func_00117010(void* L);
extern "C" void sq_pushstring(void* L, const char* s, int n);
extern "C" void func_00116CB0(void* L, int v);
extern "C" void func_00119CB0(void* L, int i);
extern "C" void func_001174D0(void* L, int i);
struct R15 { int a; int b; };
extern "C" int _regexp_capture(void* L) {
    void* obj = 0;
    int base;
    int o84;
    int o80;
    int off;
    R15 r;
    sq_getinstanceup(L, 1, &obj, 0);
    off = 0;
    sq_getstring(L, 2, &base);
    if (func_00119AD0(L) > 2) {
        sq_getinteger(L, 3, &off);
    }
    if (func_0015C220(obj, base + off, &o84, &o80) == 1) {
    int n = func_0015C290(obj);
    func_001170E0(L, 0);
    for (int i = 0; i < n; i++) {
        func_0015C2A0(obj, i, &r);
        if (r.b > 0) {
            int a = r.a;
            int e = a + r.b;
            int b = base;
            func_00117010(L);
            sq_pushstring(L, D_007AD098, -1);
            func_00116CB0(L, a - b);
            func_00119CB0(L, -3);
            sq_pushstring(L, D_007AD0A0, -1);
            func_00116CB0(L, e - b);
            func_00119CB0(L, -3);
        } else {
            func_00117010(L);
            sq_pushstring(L, D_007AD098, -1);
            func_00116CB0(L, 0);
            func_00119CB0(L, -3);
            sq_pushstring(L, D_007AD0A0, -1);
            func_00116CB0(L, 0);
            func_00119CB0(L, -3);
        }
        func_001174D0(L, -2);
    }
    return 1;
    }
    return 0;
}
/* _regexp_capture was func_0015DD40 (address 0x0015DD40); evidence: analysis/naming/names.csv */
