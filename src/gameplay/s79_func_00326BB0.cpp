#include "common.h"
extern "C" int func_00327AD0(void*);
extern "C" void func_00327B20(void*, int);
extern "C" void func_00326BB0(char* s, f32 dt) {
    if (func_00327AD0(s) == 0) {
        (*(u8*)(s + 0x201))++;
        return;
    }
    func_00327B20(s, 2);
    f32 a = *(f32*)(s + 0x204) + *(f32*)(s + 0x1A4) * dt;
    *(f32*)(s + 0x204) = a;
    if (!(*(f32*)(s + 0x204) < *(f32*)(s + 0x1A4))) *(f32*)(s + 0x204) = *(f32*)(s + 0x1A4);
    f32 b = *(f32*)(s + 0x208) + dt;
    *(f32*)(s + 0x208) = b;
    if (b < 1.0f) s[0x202] = 0; else s[0x202] = 1;
    if (!(*(f32*)(s + 0x208) <= *(f32*)(s + 0x1AC))) {
        *(f32*)(s + 0x208) = *(f32*)(s + 0x1AC);
        if (!(*(f32*)(s + 0x1B0) <= 0.0f)) (*(u8*)(s + 0x201))++;
    }
}
