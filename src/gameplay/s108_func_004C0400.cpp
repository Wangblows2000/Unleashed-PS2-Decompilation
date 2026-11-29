#include "common.h"
extern "C" int func_003D8530(void*);
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C5000(void*, int, int, int);
extern "C" u8 D_00874A00[];
extern "C" u8 D_008984D0[];
struct M { u8 f; char p[3]; void* q; };
extern "C" M* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" void func_004C0400(char* s) {
    if (func_003D8530(s + 0x1F4) == 0) {
        int h = *(int*)(s + 0x2F0);
        if (D_00873264 == 0) {
            if (D_00872C2C == 0) {
                func_002C2510(D_00874A00);
                func_00539F80(D_00874A00, (void*)func_002C2570, D_008984D0);
                D_00872C2C = 1;
            }
            D_00873264 = (M*)D_00874A00;
        }
        M* m = D_00873264;
        if (m) {
            if (m->f) {
                if (m->q) func_002C5000(m->q, h, 0xE0AAE, -1);
            }
        }
    }
}
