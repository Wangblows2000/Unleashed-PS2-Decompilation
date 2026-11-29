#include "common.h"
extern "C" char D_007EFF50[];
extern "C" char D_007F0160[];
extern "C" char D_007F0170[];
extern "C" char D_007F0180[];
extern "C" char D_007F0250[];
extern "C" char D_007F0270[];
extern "C" char D_007F02A0[];
extern "C" char D_007F02C0[];
extern "C" char D_007F02E0[];
extern "C" char D_007F0300[];
extern "C" char D_007F0320[];
extern "C" char D_007F0340[];
extern "C" char D_007F0720[];
extern "C" char D_007F0730[];
extern "C" char D_007F0740[];
extern "C" char D_007F0750[];
extern "C" char D_007F0760[];
extern "C" char D_007F0770[];
extern u8 D_00873460;
extern u32 D_00872F48;
extern "C" int D_0087F7B0[6];
extern "C" void func_002178B0(void* o, char* n);
extern "C" void func_00217920(void* o, char* n);
extern "C" void func_002191E0(void* o, char* n, f32 a, f32 b, f32 c, f32 d);
extern "C" void func_003A7EB0(char* self, f32 t) {
    char* a[10] = {D_007EFF50, D_007F0250, D_007F0270, D_007F02A0, D_007F02C0, D_007F02E0, D_007F0300, D_007F0320, D_007F0340, 0};
    for (int i = 0; a[i]; i++) {
        if (D_00873460) {
            if (t <= 0.0f) func_002178B0(self + 0x7C4, a[i]);
            else func_00217920(self + 0x7C4, a[i]);
        } else func_002191E0(self + 0x7C4, a[i], 1.0f, 1.0f, 1.0f, t);
    }
    char* b[6] = {D_007F0730, D_007F0740, D_007F0750, D_007F0760, D_007F0770, 0};
    for (int i = 0; b[i]; i++) {
        if (D_00873460) {
            if (t <= 0.0f) func_002178B0(self + 0x1C4, b[i]);
            else func_00217920(self + 0x1C4, b[i]);
        } else func_002191E0(self + 0x1C4, b[i], 1.0f, 1.0f, 1.0f, t);
    }
    if (*(int*)(D_00872F48 + 0x34)) {
        if (D_0087F7B0[5] == 0) {
        char* c[5] = {D_007F0180, D_007F0160, D_007F0170, D_007F0720, 0};
            for (int i = 0; c[i]; i++) {
                func_002178B0(*(void**)(self + 0x870), c[i]);
                func_002191E0(*(void**)(self + 0x870), c[i], 1.0f, 1.0f, 1.0f, 0.0f);
            }
        }
    }
}
