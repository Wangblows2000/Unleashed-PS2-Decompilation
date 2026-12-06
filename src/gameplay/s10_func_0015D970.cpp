#include "common.h"
extern "C" void sq_getstring(void*, int, char**);
extern "C" int func_0067DB18(char);
extern "C" void sq_pushstring(void*, char*, int);
extern "C" int func_0015D970(void* a0) {
    char* p;
    sq_getstring(a0, 2, &p);
    char* q = p;
    char c;
    while ((c = *q) != 0 && func_0067DB18(c)) q++;
    sq_pushstring(a0, q, -1);
    return 1;
}
