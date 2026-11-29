#include "common.h"
extern "C" char D_007F06B8[], D_007F0FD0[], D_007F1010[], D_007F1020[], D_007F1030[];
struct P { char pad[0x1C4]; char m[1]; };
struct O { char pad[0x50]; P* p; };
extern "C" void func_00681230(void* b, void* f, int v);
extern "C" void func_00218D20(void* a, void* b, void* c, void* d);
extern "C" void func_003B1D70(O* o, int n) {
    char buf[0x20];
    func_00681230(buf, D_007F06B8, n);
    func_00218D20(o->p->m, D_007F0FD0, D_007F1010, buf);
    if (n) {
        func_00681230(buf, D_007F06B8, n - 1);
        func_00218D20(o->p->m, D_007F0FD0, D_007F1020, buf);
    } else {
        func_00218D20(o->p->m, D_007F0FD0, D_007F1020, D_007F1030);
    }
}
