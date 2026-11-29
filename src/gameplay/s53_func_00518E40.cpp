#include "common.h"
extern "C" void func_0051CD10(int, long);
extern "C" void func_00518B00(int);
extern char D_00816B60[];
extern char* D_00873C20;
extern int D_00873C30;
extern int D_00873C34;
extern int D_00873C38;
extern int D_00873C3C;
extern int D_00873C40;
extern "C" void func_00518E40(int a, int b, char* c, int d, int e, int f) {
    if (d) D_00873C20 = (char*)d; else D_00873C20 = D_00816B60;
    func_0051CD10(e, (long)(int)D_00873C20);
    D_00873C30 = a;
    D_00873C34 = b;
    D_00873C38 = f;
    D_00873C3C = *(int*)(c + 0x30);
    D_00873C40 = e;
    func_00518B00(0);
}
