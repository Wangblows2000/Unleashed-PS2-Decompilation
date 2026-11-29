#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void* in);
extern "C" u8* D_00872F48;
extern "C" void func_004D08C0(u8* self) {
    f32 y;
    {
        C_0084A2C0 t = func_001F9D00(self + 0xC0);
        y = t.y;
    }
    f32 lim = *(f32*)(D_00872F48 + 0x168);
    int is2 = self[0x1E0] == 2;
    if (!is2) {
        if (y <= lim) {
            self[0x1E0] = 2;
            self[0x1E1] = 0;
        }
    }
}
