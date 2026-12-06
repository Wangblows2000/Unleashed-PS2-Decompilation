#include "common.h"
extern "C" void sq_getstring(void* o, s32 k, char** out);
extern "C" s32 sq_getsize(void* o, s32 k);
extern "C" s32 func_0067DB18(char c);
extern "C" void sq_pushstring(void* o, char* s, s32 n);
extern "C" s32 _string_strip(void* o) {
    char* str;
    sq_getstring(o, 2, &str);
    s32 n = sq_getsize(o, 2);
    char* e;
    char* b = str;
    while (*b != 0 && func_0067DB18(*b)) b++;
    char* s = str;
    if (n == 0) {
        e = s;
    } else {
        char* p = s + (n - 1);
        while (p != s && func_0067DB18(*p)) p--;
        e = p + 1;
    }
    sq_pushstring(o, b, e - b);
    return 1;
}
/* _string_strip was func_0015D8A0 (address 0x0015D8A0); evidence: analysis/naming/names.csv */
