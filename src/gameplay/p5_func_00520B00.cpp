#include "common.h"
extern "C" void func_00536300(int, f32, f32, f32, f32);
extern "C" void func_00536330(int, f32, f32, f32);
extern "C" s32 D_0089C684[];
extern "C" u8* D_0089C63C[];
extern "C" u8* D_0089C664[];
extern "C" s32 D_0089C698[];
extern "C" s32 D_0089C69C[];
extern "C" void func_00520B00(int a) {
    u8* p;
    switch (D_0089C684[0]) {
    case 1:
        if (a) {
            p = D_0089C664[0];
            func_00536300(2, *(f32*)(p + 0x1C), *(f32*)(p + 0x20), *(f32*)(p + 0x24), *(f32*)(p + 0x28));
            func_00536330(2, *(f32*)(p + 0x30), *(f32*)(p + 0x34), *(f32*)(p + 0x38));
        } else {
            p = D_0089C63C[0];
            func_00536300(2, *(f32*)(p + 0x1C), *(f32*)(p + 0x20), *(f32*)(p + 0x24), 0.0f);
            func_00536330(2, *(f32*)(p + 0x30), *(f32*)(p + 0x34), *(f32*)(p + 0x38));
        }
        D_0089C698[0] = 1;
        D_0089C69C[0] = 1;
        break;
    case 2:
        if (a) {
            p = D_0089C664[0];
            func_00536300(2, *(f32*)(p + 0x1C), *(f32*)(p + 0x20), *(f32*)(p + 0x24), *(f32*)(p + 0x28));
        } else {
            func_00536300(2, 0.0f, 0.0f, 0.0f, 0.0f);
        }
        D_0089C69C[0] = 1;
        break;
    }
}
