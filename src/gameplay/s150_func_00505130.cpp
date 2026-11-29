#include "common.h"
struct E { int a; int b; };
extern "C" E* D_00767490[];
extern "C" int func_00699458(int, int, int);
extern "C" int func_00697670(int);
extern "C" int func_00696EC8(void*);
extern "C" int func_00697610(int);
struct T { char pad[0x10]; int v[0x30]; };
extern "C" bool func_00505130(char* t) {
    if (*(int*)(t + 0x194) == 0) return 0;
    E* e = (E*)(t + 0x198);
    int bad = 0;
    int i;
    for (i = 0; i < 18; i++) {
        int a = e[i].a;
        if (a < 0 || e[i].b < 0) bad = 1;
        if (!bad) {
            *(int*)(t + 0x10 + i * 4) = a;
            *(int*)(t + 0xD0 + i * 4) = e[i].b;
        } else {
            *(int*)(t + 0x10 + i * 4) = 0;
            *(int*)(t + 0xD0 + i * 4) = 0;
        }
        if (i != 0) {
            func_00699458(i, 0xA0001100, 0);
            func_00697670(i);
        }
    }
    int r = func_00696EC8(t + 0x10);
    for (i = 0; i < 18; i++) {
        if (i != 0) func_00697610(i);
    }
    return r >= 0;
}
