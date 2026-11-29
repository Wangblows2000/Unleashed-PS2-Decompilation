#include "common.h"
extern "C" void func_0023B970(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" int func_0023BE20(void*, int);
extern "C" void func_004E0F70(void*, int);
extern "C" void func_0023B990(void);
extern u8 D_00880E70[];
extern u8 D_00898870[];
extern void* D_008730B0;
extern s8 D_008730B4;
extern "C" void func_004E0EC0(char* self) {
    if (D_008730B0 == 0) {
        if (D_008730B4 == 0) {
            func_0023B970(D_00880E70);
            func_00539F80(D_00880E70, (void*)func_0023B990, D_00898870);
            D_008730B4 = 1;
        }
        D_008730B0 = D_00880E70;
    }
    if (func_0023BE20(D_008730B0, 0)) {
        *(u16*)(self + 4) |= 1;
    } else if (*(s32*)(self + 0x4C)) {
        func_004E0F70(self, *(s32*)(self + 0x4C));
    }
}
