#include "common.h"
extern "C" void func_00691EC0(char*, s32);
extern "C" void func_006924C0(char*, u8, s32);
extern "C" void func_00691B10(char* p) {
    s32 t = *(u8*)(p + 0x1AC);
    switch (t) {
    case 0: func_00691EC0(p, 0); break;
    case 1: case 2: func_006924C0(p, (u8)t, 0); break;
    }
}
