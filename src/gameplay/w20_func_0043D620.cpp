// -O0. Calls func_000FD9C0 on the member at +0x34 with 1.
// Names unknown.
#include "common.h"
extern "C" void func_000FD9C0(void* p, int v);
struct O { u8 p[0x34]; u8 x34[4]; };
extern "C" void func_0043D620(O* o) {
    func_000FD9C0(o->x34, 1);
}
