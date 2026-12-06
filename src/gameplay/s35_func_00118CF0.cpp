#include "common.h"
extern "C" s32* func_0013EAD0(unsigned int n);
extern "C" void SQCollectable_Construct(void* o);
extern "C" void func_00118E10(void* o);
extern "C" void func_00118DF0(void* o);
extern "C" void func_00118DB0(void* t, s32 a);
extern "C" void func_00118C60(void* o, void* t);
extern "C" void func_001162C0(void* t, s32 f);
extern "C" void func_00149E70(void* a, void* b);
extern "C" u8 D_0084B150[];
extern "C" s32* func_00118CF0(s32* t, s32 a) {
    s32* o = func_0013EAD0(0x34);
    if (o) {
        SQCollectable_Construct(o);
        *(void**)o = D_0084B150;
        func_00118E10(o + 6);
        func_00118E10(o + 8);
        func_00118DF0(o + 10);
        s32 tmp[2];
        func_00118DB0(tmp, a);
        func_00118C60(o + 8, tmp);
        func_001162C0(tmp, -1);
        o[3] = 0;
        o[4] = 0;
        o[5] = (s32)t;
        func_00149E70(t + 15, o);
    }
    return o;
}
