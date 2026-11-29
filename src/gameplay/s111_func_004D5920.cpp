#include "common.h"
struct G { s32* p; };
extern "C" G* D_00872D68;
extern "C" void func_001FA6B0(void*, void*);
extern "C" void func_004D5F00(void*, void*, s32);
extern "C" void func_004D5920(char* s) {
    char buf[0x40];
    if (*(u8*)(s + 0x468) == 0) return;
    if (*(u8*)(s + 0x4BA) == 0) return;
    s32 v = D_00872D68->p ? *D_00872D68->p : 0;
    if (v) {
        func_001FA6B0(s + 0x510, buf);
        if (*(f32*)(s + 0x4C0) < 1.0f) {
            func_004D5F00(s, buf, 0x301);
            func_004D5F00(s, buf, 0x304);
        }
        func_004D5F00(s, buf, 0x302);
    }
}
