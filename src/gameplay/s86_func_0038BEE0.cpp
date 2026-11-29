#include "common.h"
struct A { char p[0x74]; char* f74; char q[0x178]; f32 f1f0; char r[0x14]; int f208; };
extern "C" void func_0038D7F0(void*);
extern "C" void func_0038C270(A*, char*);
extern "C" void* func_001ED970(void*);
extern "C" void func_003B1B50(void*);
extern "C" void func_0038DD50(void*, int);
extern char* D_00872F48;
struct B { char p[0x20]; f32 f20; };
extern "C" int func_0038BEE0(A* a, B* b) {
    int s = a->f208;
    if (s == 1) {
        func_0038D7F0(&a->f1f0);
        return 1;
    }
    if (s == 2) {
        func_0038D7F0(&a->f1f0);
        func_0038C270(a, a->f74 + 0x10);
        return 1;
    }
    if (!(a->f1f0 < b->f20)) {
        func_003B1B50(func_001ED970(D_00872F48));
        func_0038DD50(&a->f1f0, 2);
        func_0038D7F0(&a->f1f0);
        func_0038C270(a, a->f74 + 0x10);
        return 1;
    }
    return 0;
}
