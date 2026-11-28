#include "common.h"
extern "C" void func_00149E70(void* a, void* b);
extern "C" s32* func_0013EAD0(unsigned int n);
extern "C" u8 D_0084B1E0[];
extern "C" u8 D_0084B0A0[];
extern "C" u8 D_0084B130[];
extern "C" s32* func_00118980(s32* t, s32 a) {
    s32* o = func_0013EAD0(0x48);
    if (o) {
        *(void**)o = D_0084B1E0;
        o[1] = 0;
        o[2] = 0;
        *(void**)o = D_0084B0A0;
        *(void**)o = D_0084B130;
        o[7] = 0;
        o[8] = 0;
        o[9] = 0;
        o[10] = 0;
        o[11] = 0;
        o[12] = 0;
        o[13] = 0x1000001;
        o[14] = 0;
        o[16] = 0x1000001;
        o[17] = 0;
        o[15] = a;
        o[3] = 0;
        o[4] = 0;
        o[5] = (s32)t;
        func_00149E70(t + 15, o);
    }
    return o;
}
