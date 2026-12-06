#include "common.h"
extern "C" const u8 D_00871A88 __attribute__((section(".sdata")));
struct G_00336F90 { char pad[0x38]; s32 n38; };
extern "C" G_00336F90* D_00872F48;
struct S_00336F90 { char pad[0x80]; s32 n80; char pad84[4]; u8 b88; };
extern "C" void func_00331570(S_00336F90* s);
extern "C" void func_00336970(S_00336F90* s);
static inline bool Check(u8 f) {
    if (f) { s32 b = D_00872F48->n38 == 1; if (b) return true; return false; } return true;
}
extern "C" void func_00336F90(S_00336F90* s) {
    u8 f = D_00871A88;
    if (Check(f)) {
        if (s->b88 & 3) {
            func_00331570(s);
            return;
        }
        s32* p = &s->n80;
        if (*p >= 0) *p = *p + 1;
    } else {
        func_00336970(s);
    }
}
