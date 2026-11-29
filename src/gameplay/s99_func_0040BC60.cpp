#include "common.h"
extern "C" f32 D_007C2DC0[4];
extern "C" void func_0040CB50(void*);
extern "C" void func_0040CBE0(void*);
extern "C" char func_001F8160(int);
extern "C" void func_0040BC60(char* self) {
    *(int*)(self + 0x288) = 0;
    *(char*)(self + 0x28C) = 0;
    *(f32*)(self + 0x310) = D_007C2DC0[0];
    *(f32*)(self + 0x314) = D_007C2DC0[1];
    *(f32*)(self + 0x318) = D_007C2DC0[2];
    *(f32*)(self + 0x31C) = D_007C2DC0[3];
    *(char*)(self + 0x28F) = 0;
    switch (*(int*)(self + 0x1A4)) {
    case 0:
    case 2: func_0040CB50(self); break;
    case 1: func_0040CBE0(self); break;
    }
    *(char*)(self + 0x28D) = func_001F8160(*(int*)(self + 0x1AC));
}
