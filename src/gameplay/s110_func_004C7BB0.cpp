#include "common.h"
extern "C" char* D_00872F48;
extern "C" s32 func_003D5660(void*, void*, void*, void*);
extern "C" void func_0037B040();
extern "C" void func_0037B070();
extern "C" void func_0037B140(f32);
extern "C" void func_004C7BB0(char* self) {
    char* g = D_00872F48;
    if (func_003D5660(g + 0x100, g + 0xF0, self + 0x200, self + 0x210)) {
        switch (*(s32*)(self + 0x1A0)) {
        case 0: func_0037B040(); break;
        case 1: func_0037B070(); break;
        }
        *(s32*)(self + 0x254) = 1;
    } else {
        if (*(s32*)(self + 0x254)) {
            f32 t = *(f32*)(self + 0x1A4);
            if (t >= 0.0f) func_0037B140(t);
        }
        *(s32*)(self + 0x254) = 0;
    }
}
