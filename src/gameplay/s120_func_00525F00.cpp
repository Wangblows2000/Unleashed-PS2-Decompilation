#include "common.h"
struct T { char b[0x40]; };
extern int D_00873DCC;
extern int D_00873DC0;
extern int D_00873DA0;
extern int D_00873DC8;
extern int D_0089C960[4];
extern char D_0089C6E0[];
extern char D_00768BF0[];
extern "C" void func_005371B0(int);
extern "C" void Matrix4_Multiply(T*, void*, int);
extern "C" void func_00536A60(int, T*);
extern "C" void func_00536840(int, int);
extern "C" void func_0051E4E0(int, int);
extern "C" void func_00525F00(int a) {
    T t;
    if (D_00873DCC) {
        func_005371B0(D_00873DCC);
        D_00873DCC = 0;
    }
    Matrix4_Multiply(&t, D_0089C6E0, a);
    func_00536A60(1, &t);
    switch (D_00873DC0) {
    case 1:
    case 3:
        if (D_0089C960[0] == 0) {
            Matrix4_Multiply(&t, D_00768BF0, a);
            func_00536A60(0, &t);
            func_00536840(0, 2);
        }
        if (D_00873DA0 == 1) func_0051E4E0(a, 2);
        break;
    }
    D_00873DC8 = 1;
}
