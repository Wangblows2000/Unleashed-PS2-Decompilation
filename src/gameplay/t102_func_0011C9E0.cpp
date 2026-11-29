#include "common.h"
// Lua binding (TENTATIVE): builds a result table with three named fields and a list of strings.
extern "C" char D_007AADF8[];
extern "C" char D_007AAE00[];
extern "C" char D_007AAE08[];
extern "C" char D_007AAE10[];
extern "C" char D_007AAE18[];
struct T102Info { char* a; char* b; int c; };
extern "C" void func_00119170(void* L, int i, int* out);
extern "C" int func_00135A20(void* L, int id, T102Info* out);
extern "C" void func_00117010(void* L);
extern "C" void func_00116C00(void* L, const char* s, int n);
extern "C" void func_00116CB0(void* L, int v);
extern "C" void func_00119B90(void* L, int i, int f);
extern "C" void func_00119030(void* L, int i);
extern "C" void func_00119B60(void* L, int n);
extern "C" char* func_0011A990(void* L, int id, int i);
extern "C" int func_0011C9E0(void* L) {
    int id;
    T102Info info;
    func_00119170(L, -1, &id);
    if (func_00135A20(L, id, &info) >= 0) {
    char* a = D_007AADF8;
    char* b = a;
    if (info.a) a = info.a;
    if (info.b) b = info.b;
    func_00117010(L);
    func_00116C00(L, D_007AAE00, -1);
    func_00116C00(L, a, -1);
    func_00119B90(L, -3, 0);
    func_00116C00(L, D_007AAE08, -1);
    func_00116C00(L, b, -1);
    func_00119B90(L, -3, 0);
    func_00116C00(L, D_007AAE10, -1);
    func_00116CB0(L, info.c);
    func_00119B90(L, -3, 0);
    func_00116C00(L, D_007AAE18, -1);
    func_00117010(L);
    char* s;
    for (int i = 0; (s = func_0011A990(L, id, i)) != 0; i++) {
        func_00116C00(L, s, -1);
        func_00119030(L, -2);
        func_00119B90(L, -4, 0);
        func_00119B60(L, 1);
    }
    func_00119B90(L, -3, 0);
    return 1;
    }
    return 0;
}
