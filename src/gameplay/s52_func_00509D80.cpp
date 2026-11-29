#include "common.h"
extern "C" void func_00528A10(void* p);
struct O { char p0[0xC]; s32 f0C; char p1[0x1C - 0x10]; u32 f1C; void** f20; s32 f24; };
extern "C" void func_00509D80(O* t, u32 i) {
    if (t->f24) {
        switch (t->f0C) {
        case 0:
            func_00528A10(t->f20[0]);
            break;
        case 1:
            if (i < t->f1C) func_00528A10(t->f20[i]);
            break;
        case 2:
            break;
        }
    }
}
