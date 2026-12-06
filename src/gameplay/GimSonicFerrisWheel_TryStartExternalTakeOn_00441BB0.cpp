#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct W { char b[16]; char p[0x30]; };
extern "C" int D_00765190[];
extern "C" void func_003D7DF0(char*, int, W*, char*);
extern "C" CVector func_001F9D00(W*);
extern "C" int func_001F81F0(const CVector&, f32);
extern "C" void GimSonicFerrisWheel_StartExternalTakeOn(char*, int);
extern "C" void GimSonicFerrisWheel_TryStartExternalTakeOn(char* self, f32 f) {
    f32 t = *(f32*)(self + 0x20C);
    if (t > 0.0f) {
        *(f32*)(self + 0x20C) = t - f;
    } else {
        int i = 0;
        goto test;
    body:
        {
            W w;
            func_003D7DF0(self + 0x1A4, D_00765190[i], &w, self + 0xC0);
            if (func_001F81F0(func_001F9D00(&w), 1.0f)) {
                GimSonicFerrisWheel_StartExternalTakeOn(self, *(int*)((int)D_00765190 + (i << 2)));
                return;
            }
            i++;
        }
    test:
        if (i < 12) goto body;
    }
}
/* GimSonicFerrisWheel_TryStartExternalTakeOn was func_00441BB0 (address 0x00441BB0); evidence: analysis/naming/names.csv */
