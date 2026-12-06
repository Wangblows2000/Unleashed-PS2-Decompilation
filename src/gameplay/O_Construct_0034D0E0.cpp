#include "common.h"
extern "C" void func_0034BD30(void*);
struct M { s32 a, b, c, d; };
struct O { u8 f0; s32 f4; f32 f8; s32 fC; char pad[0x10]; M m; O(); };
O::O() {
    M* p = &m;
    p->a = 0;
    p->b = 0;
    p->c = 0;
    p->d = 0;
    func_0034BD30(p);
    f0 = 1;
    f4 = 0;
    f8 = 1.0f;
    fC = -1;
}
