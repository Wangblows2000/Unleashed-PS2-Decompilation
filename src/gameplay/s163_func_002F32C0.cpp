#include "common.h"
extern "C" u8 D_00853C30[];
extern "C" void func_002A34D0(void*);
struct S { char pad[8]; void* vt; int a[40]; int b[40]; };
extern "C" S* func_002F32C0(S* p) {
    func_002A34D0(p);
    p->vt = D_00853C30;
    for (int i = 0; i < 40; i++) { p->a[i] = 0; p->b[i] = 0; }
    return p;
}
