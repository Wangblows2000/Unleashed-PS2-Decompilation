// Clears the func_00164070 instance with func_0037E600, copies a block with func_000DB420 into a temporary with a vptr at +0xC, then calls func_0037F060 with state 6.
// Names unknown.
#include "common.h"
extern "C" u8 D_007C2DD0[], D_0084A2C0[];
extern "C" f32 D_00870468;
extern "C" void* func_00164070();
extern "C" void func_0037E600(void* p, int a);
extern "C" void func_000DB420(void* t, void* a, void* b);
extern "C" void func_0037F060(void* p, int a, f32 f, int b, int c);
extern "C" void func_00386610() {
    void* v = func_00164070();
    func_0037E600(v, 0);
    u32 t[4];
    func_000DB420(t, (u8*)v + 0xA80, D_007C2DD0);
    t[3] = (u32)D_0084A2C0;
    func_0037F060(v, 6, D_00870468, 0, 0);
}
