#include "common.h"
extern char D_00816B60[];
extern int D_00873C60;
extern int D_00873C70;
extern int D_00873C74;
extern int D_00873C78;
extern int D_00873C7C;
extern int D_00873C80;
extern int D_00873C84;
extern "C" void func_0051CD10(int, long);
extern "C" void func_0051D6D0(int);
extern "C" void func_0051D960(int a0, int a1, char* a2, int a3, int t0, int t1, int t2) {
    if (t0) {
        D_00873C60 = t0;
    } else {
        t0 = (int)D_00816B60;
        D_00873C60 = t0;
    }
    func_0051CD10(t1, t0);
    D_00873C70 = a0;
    D_00873C74 = a1;
    D_00873C78 = t2;
    D_00873C80 = a3;
    D_00873C7C = *(int*)(a2 + 0x30);
    D_00873C84 = t1;
    func_0051D6D0(0);
}
