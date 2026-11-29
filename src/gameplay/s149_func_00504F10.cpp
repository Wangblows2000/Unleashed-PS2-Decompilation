#include "common.h"
struct E { int a; int b; };
extern "C" E* D_00767490[];
extern "C" void func_00699458(int, unsigned, int);
extern "C" void func_00697670(int);
extern "C" int func_00696EC8(char*);
extern "C" void func_00697610(int);
extern "C" int func_00504F10(char* t, int idx) {
    E* tbl = D_00767490[idx];
    int bad = 0;
    int i = 0;
    do {
        E* e = &tbl[i];
        int a = e->a;
        if (a < 0 || e->b < 0) bad = 1;
        if (!bad) {
            *(int*)(t + 0x10 + i * 4) = a;
            *(int*)(t + 0xD0 + i * 4) = e->b;
        } else {
            *(int*)(t + 0x10 + i * 4) = 0;
            *(int*)(t + 0xD0 + i * 4) = 0;
        }
        if (i != 0) {
            func_00699458(i, 0xA0001100, 0);
            func_00697670(i);
        }
        i++;
    } while (i < 18);
    int r = func_00696EC8(t + 0x10);
    i = 0;
    do { func_00697610(i); i++; } while (i < 18);
    return r >= 0;
}
