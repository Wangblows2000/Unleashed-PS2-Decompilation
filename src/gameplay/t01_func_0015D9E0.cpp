#include "common.h"
extern "C" void sq_getstring(void*, int, char**);
extern "C" int func_00119400(void*, int);
extern "C" int func_0067DB18(int);
extern "C" void sq_pushstring(void*, char*, int);
extern "C" int func_0015D9E0(void* self) {
    char* str;
    sq_getstring(self, 2, &str);
    int n = func_00119400(self, 2);
    char* s = str;
    char* e;
    if (n == 0) {
        e = s;
    } else {
        char* p = s + (n - 1);
        while (p != s && func_0067DB18(*p)) p--;
        e = p + 1;
    }
    sq_pushstring(self, str, e - str);
    return 1;
}
