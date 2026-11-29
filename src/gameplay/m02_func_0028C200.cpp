#include "common.h"
struct A1 { char pad[4]; s32 kind; s32 on; };
struct T0 { char pad[0x20]; s32 busy; char pad2[0x140 - 0x24]; s32 ready; };
extern "C" void func_0028C2D0(void* a0, A1* a1, void* a2, T0* t0);
extern "C" void func_0028C400(void* a0, A1* a1, void* a2, void* a3, T0* t0);
extern "C" void func_0028C200(void* a0, A1* a1, void* a2, void* a3, T0* t0) {

    if (a1->on != 0 && t0->busy == 0 && t0->ready != 0) {
        switch (a1->kind) {
        case 0:
            return;
        case 1:
            func_0028C2D0(a0, a1, a2, t0);
            break;
        case 2:
            func_0028C400(a0, a1, a2, a3, t0);
            break;
        default:
            return;
        }
    }
}
