#include "common.h"
struct O { char pad[0x5C]; f32 x; };
extern "C" void* func_00164070();
extern "C" f32 func_00164080(void* o);
extern "C" void func_000DCC90(void* l, void* a);
extern "C" void func_0016E5E0(void* p, void* l, f32 f);
extern "C" void func_000D2760(void* l, s32 f);
extern "C" void func_001856D0(void* p, s32 k);
extern "C" void func_0016E840(void* p, void* k);
extern "C" void* D_00871AE0;
extern "C" u8 D_007C2DD0[];
extern "C" void func_00357DD0(O* o) {
    void* p = func_00164070();
    if (!(o->x < 0.0f) && func_00164080(o) > o->x) {
        char l[16];
        func_000DCC90(l, D_00871AE0);
        func_0016E5E0(p, l, 0.0f);
        func_000D2760(l, -1);
    } else {
        func_001856D0(p, 8);
        func_0016E840(p, D_007C2DD0);
    }
}
