#include "common.h"
struct G { char pad[0x20]; int a; int b; };
extern "C" G* D_00873690;
extern "C" f32 D_008708A0;
extern "C" void func_00108E40(void*, int, f32, f32, f32);
extern "C" void* func_001090D0(void*, int);
extern "C" void func_002152F0(void*, void*);
extern "C" void func_00430DF0(void*, int);
extern "C" void func_00430D40(char* t) {
    func_00108E40(t, D_00873690->a, 1.0f, 0.5f, D_008708A0);
    func_00108E40(t, D_00873690->b, 1.0f, 0.5f, D_008708A0);
    func_002152F0(func_001090D0(t, 0), t + 0xC0);
    func_002152F0(func_001090D0(t, 1), t + 0xC0);
    func_00430DF0(t, 1);
}
