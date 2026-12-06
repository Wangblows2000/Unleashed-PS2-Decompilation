#include "common.h"
extern "C" void sq_getstring(void*, int, char**);
extern "C" int sq_getsize(void*, int);
extern "C" int func_0067DB18(int);
extern "C" void sq_pushstring(void*, char*, int);
extern "C" int _string_rstrip(void* self) {
    char* str;
    sq_getstring(self, 2, &str);
    int n = sq_getsize(self, 2);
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
/* _string_rstrip was func_0015D9E0 (address 0x0015D9E0); evidence: analysis/naming/names.csv */
