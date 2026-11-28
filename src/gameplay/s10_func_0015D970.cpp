#include "common.h"
extern "C" void func_001192E0(void*, int, char**);
extern "C" int func_0067DB18(char);
extern "C" void func_00116C00(void*, char*, int);
extern "C" int func_0015D970(void* a0) {
    char* p;
    func_001192E0(a0, 2, &p);
    char* q = p;
    char c;
    while ((c = *q) != 0 && func_0067DB18(c)) q++;
    func_00116C00(a0, q, -1);
    return 1;
}
