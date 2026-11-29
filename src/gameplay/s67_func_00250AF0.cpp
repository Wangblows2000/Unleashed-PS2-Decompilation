#include "common.h"
struct Ob { char b[0x30]; };
extern "C" void func_000FE1A0(Ob*, ...);
extern "C" int func_000FD720(Ob*);
extern "C" void func_000FE160(void*, Ob*);
extern "C" void func_0025F460(void*, Ob*, int*);
extern "C" void func_000FD0C0(Ob*, int);
extern int D_00872CE8;
extern "C" void func_00250AF0(char* p) {
    if (D_00872CE8) {
        int arr[32];
        int i = 0;
        do { arr[i] = 1; i++; } while (i < 32);
        Ob a;
        func_000FE1A0(&a);
        if (func_000FD720(&a)) {
            if (*(int*)((char*)&a + 0x18) > 0x20) {
                func_000FE160(p + 0x530, &a);
                *(int*)(p + 0x3BC) = *(int*)(p + 0x3AC);
                Ob b;
                func_000FE1A0(&b, &a);
                func_0025F460(p + 0x860, &b, arr);
                func_000FD0C0(&b, -1);
                *(int*)(p + 0x3AC) = *(int*)(p + 0x894);
            }
        }
        func_000FD0C0(&a, -1);
    }
}
