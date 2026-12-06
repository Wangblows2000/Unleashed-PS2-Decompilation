// near miss: 33/62, FP constant load order (2.0f first) and 0/1 branch shape differ
#include "common.h"
class CVector { public: float x, y, z; virtual ~CVector() {} };
extern "C" float D_008709B4 __attribute__((section(".sdata")));
extern "C" float func_001F93A0(void* v);
extern "C" float func_001F96E0(const CVector& a, void* b);
extern "C" CVector func_001F9C80(void* p);
extern "C" float func_004353B0(float a, float b, float c);
extern "C" float func_004353D0(void);
extern "C" void func_00435A50(void* self, int a);
extern "C" int func_00435E70(char* self, char* other) {
    if (*(float*)(self + 0x268) <= 0.0f) {
        float len = func_001F93A0(other + 0x10);
        *(float*)(self + 0x268) = func_004353B0(len * (1.0f / func_004353D0()), 0.0f, 1.0f);
        *(float*)(self + 0x26C) = *(float*)(self + 0x268) / (2.0f * (1.0f / D_008709B4));
        float d = func_001F96E0(func_001F9C80(self + 0xC0), other + 0x10);
        int r = 1;
        if (!(d < 0.0f)) r = 0;
        *(int*)(self + 0x264) = r;
        func_00435A50(self, 1);
    }
    return 1;
}
