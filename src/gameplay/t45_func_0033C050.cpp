#include "common.h"
extern "C" char D_007D5420[], D_007D5428[], D_007D5430[];
extern "C" void func_002178B0(void* p, char* name);
extern "C" void func_0033C050(char* s) {
    char* tab[4] = { D_007D5420, D_007D5428, D_007D5430, 0 };
    int i = 0;
    goto test;
body:
    func_002178B0(s + 0x1BC, tab[i]);
    i++;
test:
    if (tab[i]) goto body;
}
