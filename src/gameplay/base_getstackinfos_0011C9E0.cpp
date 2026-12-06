#include "common.h"
// Squirrel binding (TENTATIVE): builds a result table with three named fields and a list of strings.
extern "C" char D_007AADF8[];
extern "C" char D_007AAE00[];
extern "C" char D_007AAE08[];
extern "C" char D_007AAE10[];
extern "C" char D_007AAE18[];
struct T102Info { char* a; char* b; int c; };
extern "C" void sq_getinteger(void* L, int i, int* out);
extern "C" int func_00135A20(void* L, int id, T102Info* out);
extern "C" void func_00117010(void* L);
extern "C" void sq_pushstring(void* L, const char* s, int n);
extern "C" void func_00116CB0(void* L, int v);
extern "C" void sq_newslot(void* L, int i, int f);
extern "C" void func_00119030(void* L, int i);
extern "C" void func_00119B60(void* L, int n);
extern "C" char* func_0011A990(void* L, int id, int i);
extern "C" int base_getstackinfos(void* L) {
    int id;
    T102Info info;
    sq_getinteger(L, -1, &id);
    if (func_00135A20(L, id, &info) >= 0) {
    char* a = D_007AADF8;
    char* b = a;
    if (info.a) a = info.a;
    if (info.b) b = info.b;
    func_00117010(L);
    sq_pushstring(L, D_007AAE00, -1);
    sq_pushstring(L, a, -1);
    sq_newslot(L, -3, 0);
    sq_pushstring(L, D_007AAE08, -1);
    sq_pushstring(L, b, -1);
    sq_newslot(L, -3, 0);
    sq_pushstring(L, D_007AAE10, -1);
    func_00116CB0(L, info.c);
    sq_newslot(L, -3, 0);
    sq_pushstring(L, D_007AAE18, -1);
    func_00117010(L);
    char* s;
    for (int i = 0; (s = func_0011A990(L, id, i)) != 0; i++) {
        sq_pushstring(L, s, -1);
        func_00119030(L, -2);
        sq_newslot(L, -4, 0);
        func_00119B60(L, 1);
    }
    sq_newslot(L, -3, 0);
    return 1;
    }
    return 0;
}
/* base_getstackinfos was func_0011C9E0 (address 0x0011C9E0); evidence: analysis/naming/names.csv */
