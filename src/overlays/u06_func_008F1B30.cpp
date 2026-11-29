#include "common.h"
struct S { char pad[0xAF8]; f32 x; };
extern "C" volatile f32 D_00870654;
extern "C" void func_008F1B30(S* p) {
    if (D_00870654 == p->x) {
        p->x += 0.5f;
    } else {
        p->x = D_00870654;
    }
}
