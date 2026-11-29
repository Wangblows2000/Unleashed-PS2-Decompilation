#include "common.h"
extern "C" void func_00405B20(void*);
extern "C" void func_004059B0(void*);
extern "C" void func_002A3540(void*, void*);
extern "C" void func_00403400(void*);
extern "C" void func_00403A50(void*, int, int, int);
extern "C" void func_00403910(char* self, void* a) {
    s32 i;
    *(s32*)(self + 0x7C) = 0;
    i = 0;
    *(s32*)(self + 0x80) = 0;
    *(s32*)(self + 0x84) = 0;
    *(s32*)(self + 0x74) = 0;
    goto t1;
b1:
    func_00405B20(*(char**)(self + 0x70) + i * 40);
    i++;
t1:
    if (i < *(s32*)(self + 0x5C)) goto b1;
    i = 0;
    goto t2;
b2:
    func_004059B0(*(char**)(self + 0x64) + i * 8);
    i++;
t2:
    if (i < *(s32*)(self + 0x68)) goto b2;
    if (*(s32*)(self + 0x5C) > 0) {
        s32 k = 0;
        goto t3;
    b3:
        {
            *(s32*)(*(char**)(self + 0x6C) + k * 4) = *(s32*)(*(char**)(self + 0x60) + k * 232 + 0xC4);
            k++;
        }
    t3:
        if (k < *(s32*)(self + 0x5C)) goto b3;
    }
    if (a) {
        func_002A3540(self + 0x4C, a);
        if (*(s32*)(self + 0x58)) *(s32*)(self + 0x78) = 1;
        func_00403400(self);
    }
    func_00403A50(self, 0, 0, -1);
}
