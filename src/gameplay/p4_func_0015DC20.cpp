#include "common.h"
extern "C" char D_007AD098[];
extern "C" char D_007AD0A0[];
extern "C" int sq_getinstanceup(void*, int, void**, int);
extern "C" int sq_getstring(void*, int, const char**);
extern "C" int sq_getinteger(void*, int, int*);
extern "C" void sq_pushstring(void*, const char*, int);
extern "C" int func_00119AD0(void*);
extern "C" int func_0015C220(void*, const char*, const char**, const char**);
extern "C" void func_00117010(void*);
extern "C" void func_00116CB0(void*, int);
extern "C" void func_00119CB0(void*, int);
extern "C" int _regexp_search(void* v) {
    void* inst = 0;
    const char* str;
    const char* b;
    const char* a;
    int off;
    sq_getinstanceup(v, 1, &inst, 0);
    off = 0;
    sq_getstring(v, 2, &str);
    if (func_00119AD0(v) > 2) sq_getinteger(v, 3, &off);
    if (func_0015C220(inst, str + off, &b, &a) == 1) {
        const char* e2 = a;
        const char* e1 = b;
        const char* p = str;
        func_00117010(v);
        sq_pushstring(v, D_007AD098, -1);
        func_00116CB0(v, e1 - p);
        func_00119CB0(v, -3);
        sq_pushstring(v, D_007AD0A0, -1);
        func_00116CB0(v, e2 - p);
        func_00119CB0(v, -3);
        return 1;
    }
    return 0;
}
/* _regexp_search was func_0015DC20 (address 0x0015DC20); evidence: analysis/naming/names.csv */
