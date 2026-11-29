#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct W { char b[16]; char p[0x30]; };
extern "C" int D_00765190[];
extern "C" void func_003D7DF0(char*, int, W*, char*);
extern "C" C_0084A2C0 func_001F9D00(W*);
extern "C" int func_001F81F0(const C_0084A2C0&, f32);
extern "C" void func_00441DB0(char*, int);
extern "C" void func_00441BB0(char* self, f32 f) {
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
                func_00441DB0(self, *(int*)((int)D_00765190 + (i << 2)));
                return;
            }
            i++;
        }
    test:
        if (i < 12) goto body;
    }
}
