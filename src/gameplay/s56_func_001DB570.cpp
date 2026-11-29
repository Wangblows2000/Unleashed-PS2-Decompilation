#include "common.h"
extern "C" int func_001E0920(void* a, int b);
extern "C" int func_001DC4D0(void* a);
extern "C" int func_001856C0(void* a, int b);
extern "C" int func_00167510(int a, int* b, f32* c, int d);
extern "C" f32 func_00167660(int a);
extern "C" f32 D_00872F28;
extern "C" int func_001DB570(char* self) {
    if (func_001E0920(self, 0) && !func_001DC4D0(self) && !func_001856C0(self, 0x27) && !func_001856C0(self, 0x26)) {
    f32 f = *(f32*)(self + 0xDFC);
    int h;
    f32 g;
    f32 k;
    if (func_00167510(*(int*)(self + 0x114), &h, &g, 0x134)) k = g * func_00167660(h);
    else k = D_00872F28;
    if (!(f < k)) return 1;
    }
    return 0;
}
