#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" int func_001856C0(void* a, int b);
extern "C" C_0084A2C0 func_00183250(void* a);
extern "C" f32 func_001F93A0(void* a);
extern "C" int func_00167510(int a, int* b, f32* c, int d);
extern "C" f32 func_00167660(int a);
extern "C" f32 D_00872F28;
extern "C" int func_001E06C0(char* self) {
    if (!func_001856C0(self, 7)) if (!func_001856C0(self, 8) && !func_001856C0(self, 0xA) && !func_001856C0(self, 0x34)) {
        f32 f;
        {
            C_0084A2C0 v = func_00183250(self);
            f = func_001F93A0(&v);
        }
        int h;
        f32 g;
        f32 k;
        if (func_00167510(*(int*)(self + 0x114), &h, &g, 0x68)) k = g * func_00167660(h);
        else k = D_00872F28;
        if (f < k) return 1;
    }
    return 0;
}
