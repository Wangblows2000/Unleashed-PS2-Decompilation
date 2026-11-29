#include "common.h"
extern "C" void func_0034E540(void* a);
extern "C" void* func_001ED970(void* a);
extern "C" void func_005152B0(void* a, s32 b);
extern "C" void func_00513B40(void* a, s32 b);
extern void* D_00873380;
extern void* D_00872F48;
struct O { char p[0x94]; u8 f94; };
extern "C" void func_0050BC50(O* t) {
    func_0034E540(D_00873380);
    if (t->f94 == 3) {
        func_005152B0(func_001ED970(D_00872F48), 0);
    } else {
        func_005152B0(func_001ED970(D_00872F48), 1);
    }
    func_00513B40(t, 0xC);
}
